#!/usr/bin/env python3
# Copyright 2026 George Raftopoulos
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

"""Writes the repetitive part of kenochrome.dll's C layer from api/KenoApi.h.

For each ordinary method of the API it writes three things:
  dll/keno_c_api_dom.h    the declaration of a C function
  dll/keno_c_api_dom.cc   its body in the DLL, which calls the C++ method
  dll/keno_client_dom.h   the C++ method in the user's program, which calls it

Methods with functions as arguments, and a few unusual ones, are written by
hand in the other files of dll/; HAND lists them. A new method that this script
can't translate is an error, never skipped silently.

Run it after changing KenoApi.h:

  py tools/gen_c_api.py           # writes the files
  py tools/gen_c_api.py --check   # only tells whether they are up to date
"""

import pathlib
import re
import sys
import zlib

REPO = pathlib.Path(__file__).resolve().parent.parent
COPYRIGHT = '''// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Generated from api/KenoApi.h by tools/gen_c_api.py. Don't edit.
'''

# Written by hand in dll/keno_c_api.{h,cc} and dll/keno_client.h.
# Constructors with arguments and operators are always written by hand.
HAND = {
    'CustomEvent': {'detail'},
    'EventTarget': {'addEventListener', 'removeEventListener'},
    'Element': {'classList', 'dataset', 'animate'},
    'DataTransfer': {'create'},
    'Window': {
        'navigator', 'setTimeout', 'setInterval', 'requestAnimationFrame'
    },
    'Navigator': {'clipboard'},
    'MutationObserver': {'observe', 'disconnect', 'takeRecords'},
    'ResizeObserver': {'observe', 'unobserve', 'disconnect'},
    'IntersectionObserver': {
        'observe', 'unobserve', 'disconnect', 'takeRecords'
    },
}

# Plain data, and Channel, which is a template over hand-written functions.
DATA_CLASSES = {
    'DOMRect', 'Keyframe', 'NodeOrString', 'MutationRecord',
    'ResizeObserverEntry', 'IntersectionObserverEntry', 'Channel',
    'ScriptContext'
}
# Structs that hand-written code translates.
HAND_STRUCTS = {
    'CustomEventInit', 'EventListenerOptions', 'KeyframeOptions',
    'ResizeObserverSize', 'LaunchOptions'
}

# Helper objects that only remember the element or window they came from. The
# C functions take that one: class -> (its class, how to get the helper, the
# helper's field).
HELPERS = {
    'DOMTokenList': ('Element', 'classList()', 'element_'),
    'DOMStringMap': ('Element', 'dataset()', 'element_'),
    'Clipboard': ('Window', 'navigator().clipboard()', 'window_'),
    'Navigator': ('Window', 'navigator()', 'window_'),
}

# The methods of a mixin work on the engine's object, whatever class the handle
# has, so one class can stand for all the classes that use the mixin.
MIXINS = {
    'ParentNode': 'Element',
    'ChildNode': 'Element',
    'NonDocumentTypeChildNode': 'Element',
    'NonElementParentNode': 'Document',
    'DocumentOrShadowRoot': 'Document',
    'FormControl': 'HTMLInputElement',
    'TextControl': 'HTMLInputElement',
}

ROOTS = {
    'EventTarget': 'KenoTarget',
    'Event': 'KenoEvent',
    'ObjectHandle': 'KenoObject',
    'CSSStyleDeclaration': 'KenoStyle',
}
NUMBERS = {
    'bool', 'int', 'unsigned', 'unsigned short', 'double', 'uint64_t'
}


class Error(Exception):
    pass


def match(text, i, pair):
    """The position of the bracket that closes the one at |i|."""
    depth = 0
    while True:
        depth += (text[i] == pair[0]) - (text[i] == pair[1])
        if depth == 0:
            return i
        i += 1


def blocks(text):
    """Splits into (head, body) at depth 0; body is None for `head;`."""
    result, start, i = [], 0, 0
    while i < len(text):
        c = text[i]
        if c == ';':
            result.append((' '.join(text[start:i].split()), None))
            start = i + 1
        elif c == '(':
            i = match(text, i, '()')
        elif c == '{':
            end = match(text, i, '{}')
            result.append((' '.join(text[start:i].split()), text[i + 1:end]))
            start, i = end + 1, end
        i += 1
    return [(h, b) for h, b in result if h or b]


def split_args(text):
    out, depth, current = [], 0, ''
    for c in text:
        depth += (c in '(<{') - (c in ')>}')
        if c == ',' and depth == 0:
            out.append(current)
            current = ''
        else:
            current += c
    if current.strip():
        out.append(current)
    return [a.strip() for a in out]


class Method:

    def __init__(self, returns, name, args):
        self.returns, self.name, self.params = returns, name, []
        for arg in split_args(args):
            kind, param = re.fullmatch(r'(.*?[\s&*>])(\w+)',
                                       arg.split('=')[0].strip()).groups()
            self.params.append((kind.strip(), param))


class Class:

    def __init__(self, name, bases, body, template, namespace):
        self.name, self.template, self.namespace = name, template, namespace
        self.bases = [
            b.split('::')[-1]
            for b in re.findall(r'public ([\w:]+)', bases or '')
        ]
        self.methods, self.defaults = [], []
        for head, inner in blocks(
                re.sub(r'\b(public|protected|private):', ';', body)):
            self.add(head, inner)

    def add(self, head, inner):
        n = self.name
        if (inner is not None or '(' not in head or head.startswith('using ') or
            head.endswith('= default')):
            return  # Defined in the header, or not a function.
        if head in (f'{n}()', f'~{n}()', f'{n}(const {n}&)',
                    f'{n}& operator=(const {n}&)'):
            self.defaults.append(head)
            return
        if ('operator' in head or head.startswith('template <') or
            re.match(rf'(explicit )?{n}\(', head)):
            return
        m = re.fullmatch(r'(static )?(.+?)\s*(\w+)\((.*)\)( const)?', head)
        if not m or not (m[1] or m[5]):
            raise Error(f'{n}: cannot read "{head}"')
        self.methods.append(Method(m[2], m[3], m[4]))


class Api:

    def __init__(self, text):
        self.classes, self.structs, self.casts = {}, {}, []
        text = re.sub(r'//[^\n]*', '', text)
        self.read(re.sub(r'^\s*#[^\n]*', '', text, flags=re.M), '')
        names = set()
        for c in self.classes.values():
            for m in c.methods:
                m.cname = f'keno_{c.name}_{m.name}'
                if m.cname in names:  # An overload: add its parameters.
                    m.cname += ''.join('_' + p for _, p in m.params)
                    if m.cname in names and not self.by_hand(c, m):
                        raise Error(f'two overloads are called {m.cname}')
                names.add(m.cname)
        for name, methods in HAND.items():
            missing = methods - {m.name for m in self.classes[name].methods}
            if missing:
                raise Error(f'{name} has no {missing}: update HAND')

    def read(self, text, namespace):
        for head, body in blocks(text):
            if m := re.fullmatch(r'namespace ([\w:]+)', head):
                self.read(body, '' if m[1] == 'keno' else m[1])
            elif (m := re.fullmatch(
                    r'(template <typename \w+> )?class (\w+)(?: : (.*))?',
                    head)) and body is not None:
                self.classes[m[2]] = Class(m[2], m[3], body, m[1], namespace)
            elif (m := re.fullmatch(r'struct (\w+)',
                                    head)) and body is not None:
                self.structs[m[1]] = []
                for field, _ in blocks(body):
                    f = re.fullmatch(r'(.+?[\s>])(\w+)',
                                     field.split('=')[0].strip())
                    self.structs[m[1]].append((f[1].strip(), f[2]))
            elif m := re.fullmatch(
                    r'template <> (\w+) (\w+)::as<\1>\(\) const', head):
                self.casts.append((m[2], m[1]))

    @staticmethod
    def by_hand(c, m):
        return c.name in DATA_CLASSES or m.name in HAND.get(c.name, ())

    def functions(self):
        for c in self.classes.values():
            for m in c.methods:
                if not self.by_hand(c, m):
                    yield c, m

    def root(self, name):
        """The C type behind a handle class, or None if it isn't one."""
        while name in self.classes:
            if name in ROOTS:
                return ROOTS[name]
            bases = [b for b in self.classes[name].bases if b not in MIXINS]
            if not bases:
                return None
            name = bases[0]
        return None

    def self_class(self, c):
        if c.name in MIXINS:
            return MIXINS[c.name]
        return HELPERS[c.name][0] if c.name in HELPERS else c.name

    def param(self, kind, name):
        """(C parameters, C to C++ in the DLL, statements before the call in
        the program, C++ to C in the program)."""
        bare = re.sub(r'^const |\s*&$', '', kind).strip()
        if kind in NUMBERS:
            return [f'{kind} {name}'], name, '', [name]
        if kind == 'std::string_view':
            return ([f'KenoStr {name}'], f'In({name})', '',
                    [f'internal::ToC({name})'])
        m = re.fullmatch(r'std::optional<(\w+)>', kind)
        if m and m[1] in NUMBERS:
            return ([f'const {m[1]}* {name}'], f'In({name})', '',
                    [f'internal::ToC({name})'])
        if self.root(bare):
            return ([f'const {self.root(bare)}* {name}'],
                    f'In<{bare}>({name})', '',
                    [f'internal::Access::Raw({name})'])
        if bare in self.structs and bare not in HAND_STRUCTS:
            return ([f'const Keno{bare}* {name}'], f'In(*{name})',
                    f'  internal::C{bare} c_{name}({name});\n',
                    [f'&c_{name}.value'])
        if m := re.fullmatch(r'std::vector<([\w:]+)>', bare):
            if m[1] == 'std::string_view':
                item = 'KenoStr'
            elif m[1] == 'NodeOrString':
                item = 'KenoNodeOrString'
            elif self.root(m[1]):
                item = f'const {self.root(m[1])}* const'
            else:
                raise Error(f'no translation for the parameter {kind} {name}')
            const = '' if item.endswith('const') else 'const '
            return ([f'{const}{item}* {name}', f'size_t {name}Count'],
                    f'InList<{m[1]}>({name}, {name}Count)',
                    f'  auto c_{name} = internal::ToCList({name});\n',
                    [f'c_{name}.data()', f'c_{name}.size()'])
        raise Error(f'no translation for the parameter {kind} {name}')

    def result(self, kind):
        """(C type, extra C parameters, the DLL's statement, the program's
        statements, extra arguments). CALL stands for the call."""
        if kind == 'void':
            return 'void', [], 'CALL;', '  CALL;', []
        if kind in NUMBERS:
            return kind, [], 'return CALL;', '  return CALL;', []
        if kind == 'DOMRect':
            return ('KenoRect', [], 'return Out(CALL);',
                    '  return internal::FromC(CALL);', [])
        if root := self.root(kind):
            return (root + '*', [], 'return Out(CALL);',
                    f'  return internal::Access::Adopt<{kind}>(CALL);', [])
        m = re.fullmatch(r'std::optional<(\w+)>', kind)
        if m and m[1] in NUMBERS:
            return ('bool', [f'{m[1]}* result'], 'return Out(CALL, result);',
                    f'  {m[1]} result = 0;\n'
                    f'  return CALL ? {kind}(result) : std::nullopt;',
                    ['&result'])
        m = re.fullmatch(r'std::vector<([\w:]+)>', kind)
        item = m[1] if m else kind
        root = self.root(item)
        sink = {
            'std::string': 'KenoStrSink',
            'DOMRect': 'KenoRectSink'
        }.get(item, root and root + 'Sink')
        if sink and (m or kind == 'std::string'):
            return ('void', [f'{sink} result'], 'Out(CALL, result);',
                    f'  {kind} result;\n  CALL;\n  return result;',
                    ['internal::SinkTo(&result)'])
        raise Error(f'no translation for the result {kind}')


def wrap(head, params):
    line = f'{head}({", ".join(params) or "void"})'
    if len(line) <= 76:
        return line
    return f'{head}(\n    ' + ',\n    '.join(params) + ')'


def generate_functions(api):
    """The C declarations, their bodies and the program's C++ methods."""
    header, impl, client, last = [], [], [], None
    for c, m in api.functions():
        cls = api.self_class(c)
        ret, extra, statement, client_statement, client_args = api.result(
            m.returns)
        params, args, before = [f'const {api.root(cls)}* self'], [], ''
        arguments = []
        for kind, name in m.params:
            c_params, arg, setup, c_args = api.param(kind, name)
            params += c_params
            args.append(arg)
            before += setup
            arguments += c_args
        if c.name != last:
            for out in (header, impl, client):
                out.append(f'\n// {c.name}\n')
            last = c.name
        signature = wrap(f'{ret} {m.cname}', params + extra)
        header.append(f'KENO_C_API {signature};\n')
        path = HELPERS[c.name][1] + '.' if c.name in HELPERS else ''
        call = f'In<{cls}>(self).{path}{m.name}({", ".join(args)})'
        impl.append(f'{signature} {{\n  {statement.replace("CALL", call)}\n'
                    '}\n')

        if c.name in HELPERS:
            this = HELPERS[c.name][2]
        elif c.template:
            this = 'static_cast<const Self&>(*this)'
        else:
            this = '*this'
        arguments = [f'internal::Access::Raw({this})'
                    ] + arguments + client_args
        call = f'{m.cname}({", ".join(arguments)})'
        scope = f'{c.name}<Self>' if c.template else c.name
        cpp_params = ', '.join(f'{k} {n}' for k, n in m.params)
        client.append(
            ('template <typename Self>\n' if c.template else '') +
            f'inline {m.returns} {scope}::{m.name}({cpp_params}) const {{\n' +
            before + client_statement.replace('CALL', call) + '\n}\n')

    for out in (header, impl, client):
        out.append('\n// Checked casts: whether the object is of that class\n')
    for base, target in api.casts:
        name, kind = f'keno_{base}_is{target}', api.root(base)
        header.append(f'KENO_C_API bool {name}(const {kind}* self);\n')
        impl.append(
            f'bool {name}(const {kind}* self) {{\n'
            f'  return static_cast<bool>(In<{base}>(self).as<{target}>());\n'
            '}\n')
        client.append(
            f'template <>\ninline {target} {base}::as<{target}>() const {{\n'
            f'  return {name}(internal::Access::Raw(*this))\n'
            f'             ? internal::Access::Cast<{target}>(*this)\n'
            f'             : {target}();\n}}\n')
    return ''.join(header), ''.join(impl), ''.join(client)


def generate_structs(api):
    """The C option structs, and how each side translates them."""
    header, impl, client = '', '', ''
    for name, fields in api.structs.items():
        if name in HAND_STRUCTS:
            continue
        struct, reads, writes, stores = [], [], [], []
        for kind, field in fields:
            m = re.fullmatch(r'std::(vector|optional)<([\w:]+)>', kind)
            if kind in NUMBERS:
                struct.append(f'{kind} {field};')
                reads.append(f'o.{field} = c.{field};')
                writes.append(f'value.{field} = o.{field};')
            elif kind == 'std::string_view':
                struct.append(f'KenoStr {field};')
                reads.append(f'o.{field} = In(c.{field});')
                writes.append(f'value.{field} = ToC(o.{field});')
            elif api.root(kind):
                struct.append(f'const {api.root(kind)}* {field};')
                reads.append(f'o.{field} = In<{kind}>(c.{field});')
                writes.append(f'value.{field} = Access::Raw(o.{field});')
            elif m and m[1] == 'optional' and m[2] in NUMBERS:
                struct.append(f'const {m[2]}* {field};  // NULL: unset')
                reads.append(f'o.{field} = In(c.{field});')
                writes.append(f'value.{field} = ToC(o.{field});')
            elif m and m[1] == 'vector' and m[2] in ('std::string', 'double'):
                source = f'o.{field}'
                item = 'double'
                if m[2] == 'std::string':
                    item = 'KenoStr'
                    stores.append(f'std::vector<KenoStr> {field};')
                    writes.append(f'{field} = ToCList(o.{field});')
                    source = field
                struct += [f'const {item}* {field};', f'size_t {field}Count;']
                reads.append(
                    f'o.{field} = InList<{m[2]}>(c.{field}, c.{field}Count);')
                writes += [
                    f'value.{field} = {source}.data();',
                    f'value.{field}Count = {source}.size();'
                ]
            else:
                raise Error(f'{name}: no translation for {kind} {field}')
        header += (f'\ntypedef struct Keno{name} {{\n  ' +
                   '\n  '.join(struct) + f'\n}} Keno{name};\n')
        impl += (f'\n{name} In(const Keno{name}& c) {{\n  {name} o;\n  ' +
                 '\n  '.join(reads) + '\n  return o;\n}\n')
        client += (f'\n// Points into the options, which must outlive it.\n'
                   f'struct C{name} {{\n'
                   f'  explicit C{name}(const {name}& o) {{\n    ' +
                   '\n    '.join(writes) + '\n  }\n  ' +
                   '\n  '.join([f'Keno{name} value = {{}};'] + stores) +
                   '\n};\n')
    return header, impl, client


def generate_defaults(api):
    result = '\n// Constructors, copies and destructors\n'
    for c in api.classes.values():
        scope = (c.namespace + '::' if c.namespace else '') + c.name
        for head in c.defaults:
            special = head.replace(f'{c.name}& operator', 'operator')
            returns = f'{scope}& ' if special != head else ''
            result += f'inline {returns}{scope}::{special} = default;\n'
    return result


def generate(api, hand_header):
    c_structs, dll_structs, client_structs = generate_structs(api)
    c_functions, dll_functions, client_functions = generate_functions(api)
    version = zlib.crc32((hand_header + c_structs + c_functions).encode())
    return {
        'keno_c_api_dom.h':
        COPYRIGHT + f'''
// Included only by keno_c_api.h.

#ifndef KENOCHROME_DLL_KENO_C_API_DOM_H_
#define KENOCHROME_DLL_KENO_C_API_DOM_H_

// Identifies this exact set of functions and structs. keno_run() refuses a
// program that was compiled with different ones.
#define KENO_C_API_VERSION 0x{version:08X}u

// Options: the structs of the same names in KenoApi.h.
{c_structs}
// One function per method of KenoApi.h's classes: keno_Class_method().
#ifdef __cplusplus
extern "C" {{
#endif
{c_functions}
#ifdef __cplusplus
}}  // extern "C"
#endif

#endif  // KENOCHROME_DLL_KENO_C_API_DOM_H_
''',
        'keno_c_api_dom.cc':
        COPYRIGHT + f'''
#include "kenochrome/dll/keno_c_api_convert.h"

namespace keno::internal {{
{dll_structs}
}}  // namespace keno::internal

using namespace keno;  // NOLINT: the names in KenoApi.h
using internal::In;
using internal::InList;
using internal::Out;

extern "C" {{
{dll_functions}
}}  // extern "C"
''',
        'keno_client_dom.h':
        COPYRIGHT + f'''
// Included only by keno_client.h.

#ifndef KENOCHROME_DLL_KENO_CLIENT_DOM_H_
#define KENOCHROME_DLL_KENO_CLIENT_DOM_H_

namespace keno {{

namespace internal {{
{client_structs}
}}  // namespace internal
{generate_defaults(api)}{client_functions}
}}  // namespace keno

#endif  // KENOCHROME_DLL_KENO_CLIENT_DOM_H_
''',
    }


def main():
    check = sys.argv[1:] == ['--check']
    if sys.argv[1:] and not check:
        sys.exit(__doc__)
    try:
        api = Api((REPO / 'api/KenoApi.h').read_text(encoding='utf-8'))
        files = generate(
            api, (REPO / 'dll/keno_c_api.h').read_text(encoding='utf-8'))
    except Error as e:
        sys.exit(f'gen_c_api.py: {e}')
    stale = []
    for name, text in files.items():
        path = REPO / 'dll' / name
        if path.exists() and path.read_text(encoding='utf-8') == text:
            continue
        stale.append(name)
        if not check:
            path.write_text(text, encoding='utf-8', newline='\n')
    if check and stale:
        sys.exit('out of date, run tools/gen_c_api.py: ' + ', '.join(stale))
    count = sum(1 for _ in api.functions()) + len(api.casts)
    print(f'{count} functions; ' +
          (f'updated {", ".join(stale)}' if stale else 'up to date'))


if __name__ == '__main__':
    main()
