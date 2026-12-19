// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Implementation of KenoApi.h's style sheets, shadow trees, templates, slots,
// dialogs and popovers.

#include <utility>

#include "kenochrome/api/keno_page.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_assigned_nodes_options.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_css_style_sheet_init.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_observable_array_css_style_sheet.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_shadow_root_init.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_shadow_root_mode.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_show_popover_options.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_slot_assignment_mode.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_union_boolean_togglepopoveroptions.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_union_medialist_string.h"
#include "third_party/blink/renderer/core/css/css_rule.h"
#include "third_party/blink/renderer/core/css/css_rule_list.h"
#include "third_party/blink/renderer/core/css/css_style_rule.h"
#include "third_party/blink/renderer/core/css/css_style_sheet.h"
#include "third_party/blink/renderer/core/css/style_sheet_list.h"
#include "third_party/blink/renderer/core/dom/document.h"
#include "third_party/blink/renderer/core/dom/document_fragment.h"
#include "third_party/blink/renderer/core/dom/shadow_root.h"
#include "third_party/blink/renderer/core/execution_context/agent.h"
#include "third_party/blink/renderer/core/html/html_dialog_element.h"
#include "third_party/blink/renderer/core/html/html_element.h"
#include "third_party/blink/renderer/core/html/html_slot_element.h"
#include "third_party/blink/renderer/core/html/html_template_element.h"
#include "third_party/blink/renderer/core/html_names.h"

namespace keno {

using internal::Access;
using internal::GetAs;
using internal::GetNode;
using internal::Page;
using internal::ToAtomic;
using internal::ToBlink;
using internal::ToStd;

// CSSRule -----------------------------------------------------------------------

namespace {

std::vector<CSSRule> ToRules(blink::CSSRuleList* list) {
  std::vector<CSSRule> result;
  for (unsigned i = 0; list && i < list->length(); ++i) {
    result.push_back(Access::WrapObject<CSSRule>(list->ItemInternal(i)));
  }
  return result;
}

blink::CSSRule* GetRule(const CSSRule& handle) {
  return Access::GetObject<blink::CSSRule>(handle);
}

// CSSRule is a handle to any rule, so check.
blink::CSSStyleRule* GetStyleRule(const CSSRule& handle) {
  blink::CSSRule* rule = GetRule(handle);
  bool ok = rule && rule->GetType() == blink::CSSRule::kStyleRule;
  return ok ? static_cast<blink::CSSStyleRule*>(rule) : nullptr;
}

blink::LocalDOMWindow* CurrentWindow() {
  Page* page = Page::Current();
  return page ? page->window() : nullptr;
}

}  // namespace

int CSSRule::type() const {
  blink::CSSRule* rule = GetRule(*this);
  return rule ? rule->type() : 0;
}

std::string CSSRule::cssText() const {
  blink::CSSRule* rule = GetRule(*this);
  return rule ? ToStd(rule->cssText()) : std::string();
}

CSSRule CSSRule::parentRule() const {
  blink::CSSRule* rule = GetRule(*this);
  return Access::WrapObject<CSSRule>(rule ? rule->parentRule() : nullptr);
}

CSSStyleSheet CSSRule::parentStyleSheet() const {
  blink::CSSRule* rule = GetRule(*this);
  return Access::WrapObject<CSSStyleSheet>(rule ? rule->parentStyleSheet()
                                                : nullptr);
}

std::vector<CSSRule> CSSRule::cssRules() const {
  blink::CSSRule* rule = GetRule(*this);
  return ToRules(rule ? rule->cssRules() : nullptr);
}

template <>
CSSStyleRule CSSRule::as<CSSStyleRule>() const {
  return Access::WrapObject<CSSStyleRule>(GetStyleRule(*this));
}

std::string CSSStyleRule::selectorText() const {
  blink::CSSStyleRule* rule = GetStyleRule(*this);
  return rule ? ToStd(rule->selectorText()) : std::string();
}

void CSSStyleRule::setSelectorText(std::string_view selector) const {
  blink::CSSStyleRule* rule = GetStyleRule(*this);
  blink::LocalDOMWindow* window = CurrentWindow();
  if (rule && window) {
    rule->setSelectorText(window, ToBlink(selector));
  }
}

CSSStyleDeclaration CSSStyleRule::style() const {
  blink::CSSStyleRule* rule = GetStyleRule(*this);
  return Access::WrapStyle(rule ? rule->style() : nullptr, CurrentWindow());
}

// CSSStyleSheet -----------------------------------------------------------------

namespace {

blink::CSSStyleSheet* GetSheet(const CSSStyleSheet& handle) {
  return Access::GetObject<blink::CSSStyleSheet>(handle);
}

}  // namespace

CSSStyleSheet::CSSStyleSheet() = default;

CSSStyleSheet::CSSStyleSheet(std::string_view cssText,
                             const CSSStyleSheetInit& options) {
  blink::LocalDOMWindow* window = CurrentWindow();
  blink::Document* document = window ? window->document() : nullptr;
  if (!document) {
    return;
  }
  auto* init = blink::CSSStyleSheetInit::Create();
  init->setDisabled(options.disabled);
  init->setMedia(blink::MakeGarbageCollected<blink::V8UnionMediaListOrString>(
      ToBlink(options.media)));
  blink::DummyExceptionStateForTesting exception_state;
  blink::CSSStyleSheet* sheet =
      blink::CSSStyleSheet::Create(*document, init, exception_state);
  if (sheet && !exception_state.HadException()) {
    ref_ = std::make_shared<internal::ObjectRef>(sheet);
    replaceSync(cssText);
  }
}

std::vector<CSSRule> CSSStyleSheet::cssRules() const {
  blink::CSSStyleSheet* sheet = GetSheet(*this);
  if (!sheet) {
    return {};
  }
  blink::DummyExceptionStateForTesting exception_state;
  return ToRules(sheet->cssRules(exception_state));
}

bool CSSStyleSheet::insertRule(std::string_view rule, unsigned index) const {
  blink::CSSStyleSheet* sheet = GetSheet(*this);
  if (!sheet) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  sheet->insertRule(ToBlink(rule), index, exception_state);
  return !exception_state.HadException();
}

bool CSSStyleSheet::deleteRule(unsigned index) const {
  blink::CSSStyleSheet* sheet = GetSheet(*this);
  if (!sheet) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  sheet->deleteRule(index, exception_state);
  return !exception_state.HadException();
}

bool CSSStyleSheet::replaceSync(std::string_view cssText) const {
  blink::CSSStyleSheet* sheet = GetSheet(*this);
  if (!sheet) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  sheet->replaceSync(ToBlink(cssText), exception_state);
  return !exception_state.HadException();
}

bool CSSStyleSheet::disabled() const {
  blink::CSSStyleSheet* sheet = GetSheet(*this);
  return sheet && sheet->disabled();
}

void CSSStyleSheet::setDisabled(bool disabled) const {
  if (blink::CSSStyleSheet* sheet = GetSheet(*this)) {
    sheet->setDisabled(disabled);
  }
}

Node CSSStyleSheet::ownerNode() const {
  blink::CSSStyleSheet* sheet = GetSheet(*this);
  return Access::Wrap<Node>(sheet ? sheet->ownerNode() : nullptr);
}

// DocumentOrShadowRoot ----------------------------------------------------------

namespace {

blink::TreeScope* GetScope(const EventTarget& handle) {
  blink::Node* node = GetNode(handle);
  if (auto* document = blink::DynamicTo<blink::Document>(node)) {
    return document;
  }
  return blink::DynamicTo<blink::ShadowRoot>(node);
}

}  // namespace

template <typename Self>
Element DocumentOrShadowRoot<Self>::activeElement() const {
  // Document has its own version, which falls back to <body>.
  const Self& self = static_cast<const Self&>(*this);
  if (auto* document = GetAs<blink::Document>(self)) {
    return Access::Wrap<Element>(document->activeElement());
  }
  blink::TreeScope* scope = GetScope(self);
  return Access::Wrap<Element>(scope ? scope->activeElement() : nullptr);
}

template <typename Self>
Element DocumentOrShadowRoot<Self>::elementFromPoint(double x, double y) const {
  blink::TreeScope* scope = GetScope(static_cast<const Self&>(*this));
  return Access::Wrap<Element>(scope ? scope->elementFromPoint(x, y) : nullptr);
}

template <typename Self>
std::vector<Element> DocumentOrShadowRoot<Self>::elementsFromPoint(
    double x,
    double y) const {
  std::vector<Element> result;
  if (auto* scope = GetScope(static_cast<const Self&>(*this))) {
    for (const auto& element : scope->elementsFromPoint(x, y)) {
      result.push_back(Access::Wrap<Element>(element.Get()));
    }
  }
  return result;
}

template <typename Self>
std::vector<CSSStyleSheet> DocumentOrShadowRoot<Self>::styleSheets() const {
  std::vector<CSSStyleSheet> result;
  blink::TreeScope* scope = GetScope(static_cast<const Self&>(*this));
  if (!scope) {
    return result;
  }
  blink::StyleSheetList& list = scope->StyleSheets();
  for (unsigned i = 0; i < list.length(); ++i) {
    blink::StyleSheet* sheet = list.item(i);
    if (sheet && sheet->IsCSSStyleSheet()) {  // not XSLT
      result.push_back(Access::WrapObject<CSSStyleSheet>(sheet));
    }
  }
  return result;
}

template <typename Self>
std::vector<CSSStyleSheet> DocumentOrShadowRoot<Self>::adoptedStyleSheets()
    const {
  std::vector<CSSStyleSheet> result;
  blink::TreeScope* scope = GetScope(static_cast<const Self&>(*this));
  if (scope && scope->HasAdoptedStyleSheets()) {
    for (const auto& sheet : *scope->AdoptedStyleSheets()) {
      result.push_back(Access::WrapObject<CSSStyleSheet>(sheet.Get()));
    }
  }
  return result;
}

template <typename Self>
bool DocumentOrShadowRoot<Self>::setAdoptedStyleSheets(
    const std::vector<CSSStyleSheet>& sheets) const {
  blink::TreeScope* scope = GetScope(static_cast<const Self&>(*this));
  if (!scope) {
    return false;
  }
  blink::HeapVector<blink::Member<blink::CSSStyleSheet>> blink_sheets;
  for (const CSSStyleSheet& handle : sheets) {
    blink::CSSStyleSheet* sheet = GetSheet(handle);
    // Blink checks these in the JavaScript side of the list, which the calls
    // below don't go through.
    if (!sheet || !sheet->IsConstructed() ||
        sheet->ConstructorDocument() != &scope->GetDocument()) {
      return false;
    }
    blink_sheets.push_back(sheet);
  }
  scope->ClearAdoptedStyleSheets();
  scope->AppendAdoptedStyleSheets(std::move(blink_sheets));
  return true;
}

template class DocumentOrShadowRoot<Document>;
template class DocumentOrShadowRoot<ShadowRoot>;

// Shadow trees ------------------------------------------------------------------

ShadowRoot Element::attachShadow(const ShadowRootInit& options) const {
  auto* e = GetAs<blink::Element>(*this);
  auto mode = blink::V8ShadowRootMode::Create(ToBlink(options.mode));
  auto slots =
      blink::V8SlotAssignmentMode::Create(ToBlink(options.slotAssignment));
  if (!e || !mode || !slots) {
    return ShadowRoot();
  }
  // The init dictionary can only be created with an isolate here, because
  // `mode` is required. It doesn't run any JavaScript.
  auto* init =
      blink::ShadowRootInit::Create(e->GetDocument().GetAgent().isolate());
  init->setMode(*mode);
  init->setSlotAssignment(*slots);
  init->setDelegatesFocus(options.delegatesFocus);
  init->setClonable(options.clonable);
  init->setSerializable(options.serializable);
  blink::DummyExceptionStateForTesting exception_state;
  blink::ShadowRoot* root = e->attachShadow(init, exception_state);
  return Access::Wrap<ShadowRoot>(exception_state.HadException() ? nullptr
                                                                 : root);
}

ShadowRoot Element::shadowRoot() const {
  auto* e = GetAs<blink::Element>(*this);
  return Access::Wrap<ShadowRoot>(e ? e->OpenShadowRoot() : nullptr);
}

std::string Element::slot() const {
  return getAttribute("slot");
}

void Element::setSlot(std::string_view name) const {
  setAttribute("slot", name);
}

HTMLSlotElement Element::assignedSlot() const {
  auto* e = GetAs<blink::Element>(*this);
  return Access::Wrap<HTMLSlotElement>(e ? e->assignedSlotForBinding()
                                         : nullptr);
}

ShadowRoot::ShadowRoot() = default;
ShadowRoot::~ShadowRoot() = default;
ShadowRoot::ShadowRoot(const ShadowRoot&) = default;
ShadowRoot& ShadowRoot::operator=(const ShadowRoot&) = default;

template <>
ShadowRoot EventTarget::as<ShadowRoot>() const {
  return Access::Wrap<ShadowRoot>(GetAs<blink::ShadowRoot>(*this));
}

Element ShadowRoot::host() const {
  auto* root = GetAs<blink::ShadowRoot>(*this);
  return Access::Wrap<Element>(root ? &root->host() : nullptr);
}

std::string ShadowRoot::mode() const {
  auto* root = GetAs<blink::ShadowRoot>(*this);
  if (!root) {
    return std::string();
  }
  return root->IsOpen() ? "open" : "closed";
}

bool ShadowRoot::delegatesFocus() const {
  auto* root = GetAs<blink::ShadowRoot>(*this);
  return root && root->delegatesFocus();
}

std::string ShadowRoot::slotAssignment() const {
  auto* root = GetAs<blink::ShadowRoot>(*this);
  if (!root) {
    return std::string();
  }
  return root->slotAssignment() == blink::V8SlotAssignmentMode::Enum::kManual
             ? "manual"
             : "named";
}

std::string ShadowRoot::innerHTML() const {
  auto* root = GetAs<blink::ShadowRoot>(*this);
  return root ? ToStd(root->innerHTML()) : std::string();
}

bool ShadowRoot::setInnerHTML(std::string_view html) const {
  auto* root = GetAs<blink::ShadowRoot>(*this);
  if (!root) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  root->SetInnerHTMLWithoutTrustedTypes(ToBlink(html), exception_state);
  return !exception_state.HadException();
}

// Template and slot -------------------------------------------------------------

template <>
HTMLTemplateElement EventTarget::as<HTMLTemplateElement>() const {
  return Access::Wrap<HTMLTemplateElement>(
      GetAs<blink::HTMLTemplateElement>(*this));
}

DocumentFragment HTMLTemplateElement::content() const {
  auto* e = GetAs<blink::HTMLTemplateElement>(*this);
  return Access::Wrap<DocumentFragment>(e ? e->content() : nullptr);
}

template <>
HTMLSlotElement EventTarget::as<HTMLSlotElement>() const {
  return Access::Wrap<HTMLSlotElement>(GetAs<blink::HTMLSlotElement>(*this));
}

std::string HTMLSlotElement::name() const {
  return getAttribute("name");
}

void HTMLSlotElement::setName(std::string_view name) const {
  setAttribute("name", name);
}

std::vector<Node> HTMLSlotElement::assignedNodes(bool flatten) const {
  std::vector<Node> result;
  if (auto* e = GetAs<blink::HTMLSlotElement>(*this)) {
    auto* options = blink::AssignedNodesOptions::Create();
    options->setFlatten(flatten);
    for (const auto& node : e->AssignedNodesForBinding(options)) {
      result.push_back(Access::Wrap<Node>(node.Get()));
    }
  }
  return result;
}

std::vector<Element> HTMLSlotElement::assignedElements(bool flatten) const {
  std::vector<Element> result;
  for (const Node& node : assignedNodes(flatten)) {
    if (Element element = node.as<Element>()) {
      result.push_back(element);
    }
  }
  return result;
}

bool HTMLSlotElement::assign(const std::vector<Node>& nodes) const {
  auto* e = GetAs<blink::HTMLSlotElement>(*this);
  if (!e) {
    return false;
  }
  blink::HeapVector<blink::Member<blink::Node>> blink_nodes;
  for (const Node& handle : nodes) {
    blink::Node* node = GetNode(handle);
    if (!node || !(node->IsElementNode() || node->IsTextNode())) {
      return false;
    }
    blink_nodes.push_back(node);
  }
  e->Assign(blink_nodes);
  return true;
}

// Dialog --------------------------------------------------------------------------

template <>
HTMLDialogElement EventTarget::as<HTMLDialogElement>() const {
  return Access::Wrap<HTMLDialogElement>(
      GetAs<blink::HTMLDialogElement>(*this));
}

bool HTMLDialogElement::open() const {
  auto* e = GetAs<blink::HTMLDialogElement>(*this);
  return e && e->IsOpen();
}

bool HTMLDialogElement::show() const {
  auto* e = GetAs<blink::HTMLDialogElement>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->show(exception_state);
  return !exception_state.HadException();
}

bool HTMLDialogElement::showModal() const {
  auto* e = GetAs<blink::HTMLDialogElement>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->showModal(exception_state);
  return !exception_state.HadException();
}

void HTMLDialogElement::close() const {
  if (auto* e = GetAs<blink::HTMLDialogElement>(*this)) {
    e->close();
  }
}

void HTMLDialogElement::close(std::string_view returnValue) const {
  if (auto* e = GetAs<blink::HTMLDialogElement>(*this)) {
    e->close(ToBlink(returnValue));
  }
}

void HTMLDialogElement::requestClose() const {
  if (auto* e = GetAs<blink::HTMLDialogElement>(*this)) {
    blink::DummyExceptionStateForTesting exception_state;
    e->requestClose(exception_state);
  }
}

std::string HTMLDialogElement::returnValue() const {
  auto* e = GetAs<blink::HTMLDialogElement>(*this);
  return e ? ToStd(e->returnValue()) : std::string();
}

void HTMLDialogElement::setReturnValue(std::string_view value) const {
  if (auto* e = GetAs<blink::HTMLDialogElement>(*this)) {
    e->setReturnValue(ToBlink(value));
  }
}

std::string HTMLDialogElement::closedBy() const {
  auto* e = GetAs<blink::HTMLDialogElement>(*this);
  return e ? ToStd(e->closedBy()) : std::string();
}

void HTMLDialogElement::setClosedBy(std::string_view closedBy) const {
  if (auto* e = GetAs<blink::HTMLDialogElement>(*this)) {
    e->setClosedBy(ToBlink(closedBy));
  }
}

// Popover -------------------------------------------------------------------------

std::string Element::popover() const {
  auto* e = GetAs<blink::HTMLElement>(*this);
  if (!e || !e->IsPopover()) {
    return std::string();
  }
  switch (e->PopoverType()) {
    case blink::PopoverValueType::kAuto:
      return "auto";
    case blink::PopoverValueType::kHint:
      return "hint";
    default:
      return "manual";
  }
}

void Element::setPopover(std::string_view popover) const {
  setAttribute("popover", popover);
}

bool Element::showPopover() const {
  auto* e = GetAs<blink::HTMLElement>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->showPopover(exception_state);
  return !exception_state.HadException();
}

bool Element::showPopover(const Element& source) const {
  auto* e = GetAs<blink::HTMLElement>(*this);
  auto* source_element = GetAs<blink::HTMLElement>(source);
  if (!e || !source_element) {
    return false;
  }
  auto* options = blink::ShowPopoverOptions::Create();
  options->setSource(source_element);
  blink::DummyExceptionStateForTesting exception_state;
  e->showPopover(options, exception_state);
  return !exception_state.HadException();
}

bool Element::hidePopover() const {
  auto* e = GetAs<blink::HTMLElement>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->hidePopover(exception_state);
  return !exception_state.HadException();
}

bool Element::togglePopover(std::optional<bool> force) const {
  auto* e = GetAs<blink::HTMLElement>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  bool open =
      force ? e->togglePopover(
                  blink::MakeGarbageCollected<
                      blink::V8UnionBooleanOrTogglePopoverOptions>(*force),
                  exception_state)
            : e->togglePopover(exception_state);
  return !exception_state.HadException() && open;
}

}  // namespace keno
