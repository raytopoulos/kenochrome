// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Implementation of KenoApi.h's form classes.

#include <limits>

#include "kenochrome/api/keno_api_access.h"
#include "third_party/blink/renderer/core/html/forms/html_button_element.h"
#include "third_party/blink/renderer/core/html/forms/html_form_control_element.h"
#include "third_party/blink/renderer/core/html/forms/html_form_controls_collection.h"
#include "third_party/blink/renderer/core/html/forms/html_form_element.h"
#include "third_party/blink/renderer/core/html/forms/html_input_element.h"
#include "third_party/blink/renderer/core/html/forms/html_option_element.h"
#include "third_party/blink/renderer/core/html/forms/html_options_collection.h"
#include "third_party/blink/renderer/core/html/forms/html_select_element.h"
#include "third_party/blink/renderer/core/html/forms/html_text_area_element.h"
#include "third_party/blink/renderer/core/html/forms/text_control_element.h"
#include "third_party/blink/renderer/core/html_names.h"

namespace keno {

using internal::Access;
using internal::GetAs;
using internal::ToAtomic;
using internal::ToBlink;
using internal::ToStd;

namespace {

// Properties that only mirror an attribute (Reflect in the WebIDL).

std::string Attr(const EventTarget& handle, const blink::QualifiedName& name) {
  auto* e = GetAs<blink::Element>(handle);
  return e ? ToStd(e->FastGetAttribute(name)) : std::string();
}

void SetAttr(const EventTarget& handle,
             const blink::QualifiedName& name,
             std::string_view value) {
  if (auto* e = GetAs<blink::Element>(handle)) {
    e->setAttribute(name, ToAtomic(value));
  }
}

bool BoolAttr(const EventTarget& handle, const blink::QualifiedName& name) {
  auto* e = GetAs<blink::Element>(handle);
  return e && e->FastHasAttribute(name);
}

void SetBoolAttr(const EventTarget& handle,
                 const blink::QualifiedName& name,
                 bool value) {
  if (auto* e = GetAs<blink::Element>(handle)) {
    e->SetBooleanAttribute(name, value);
  }
}

}  // namespace

// FormControl -------------------------------------------------------------------

template <typename Self>
std::string FormControl<Self>::name() const {
  return Attr(static_cast<const Self&>(*this), blink::html_names::kNameAttr);
}

template <typename Self>
void FormControl<Self>::setName(std::string_view name) const {
  SetAttr(static_cast<const Self&>(*this), blink::html_names::kNameAttr, name);
}

template <typename Self>
std::string FormControl<Self>::type() const {
  auto* c = GetAs<blink::HTMLFormControlElement>(static_cast<const Self&>(*this));
  return c ? ToStd(c->type()) : std::string();
}

template <typename Self>
bool FormControl<Self>::disabled() const {
  return BoolAttr(static_cast<const Self&>(*this),
                  blink::html_names::kDisabledAttr);
}

template <typename Self>
void FormControl<Self>::setDisabled(bool disabled) const {
  SetBoolAttr(static_cast<const Self&>(*this), blink::html_names::kDisabledAttr,
              disabled);
}

template <typename Self>
HTMLFormElement FormControl<Self>::form() const {
  auto* c = GetAs<blink::HTMLFormControlElement>(static_cast<const Self&>(*this));
  return Access::Wrap<HTMLFormElement>(c ? c->formOwner() : nullptr);
}

template <typename Self>
bool FormControl<Self>::willValidate() const {
  auto* c = GetAs<blink::HTMLFormControlElement>(static_cast<const Self&>(*this));
  return c && c->willValidate();
}

template <typename Self>
bool FormControl<Self>::checkValidity() const {
  auto* c = GetAs<blink::HTMLFormControlElement>(static_cast<const Self&>(*this));
  return c && c->checkValidity();
}

template <typename Self>
bool FormControl<Self>::reportValidity() const {
  auto* c = GetAs<blink::HTMLFormControlElement>(static_cast<const Self&>(*this));
  return c && c->reportValidity();
}

template <typename Self>
std::string FormControl<Self>::validationMessage() const {
  auto* c = GetAs<blink::HTMLFormControlElement>(static_cast<const Self&>(*this));
  return c ? ToStd(c->validationMessage()) : std::string();
}

template <typename Self>
void FormControl<Self>::setCustomValidity(std::string_view message) const {
  auto* c = GetAs<blink::HTMLFormControlElement>(static_cast<const Self&>(*this));
  if (c) {
    c->setCustomValidity(ToBlink(message));
  }
}

// TextControl -------------------------------------------------------------------

template <typename Self>
std::string TextControl<Self>::value() const {
  auto* c = GetAs<blink::TextControlElement>(static_cast<const Self&>(*this));
  return c ? ToStd(c->Value()) : std::string();
}

template <typename Self>
bool TextControl<Self>::setValue(std::string_view value) const {
  const Self& self = static_cast<const Self&>(*this);
  if (auto* input = GetAs<blink::HTMLInputElement>(self)) {
    // Fails for a file input: only the user can choose files.
    blink::DummyExceptionStateForTesting exception_state;
    input->setValueForBinding(ToBlink(value), exception_state);
    return !exception_state.HadException();
  }
  if (auto* text_area = GetAs<blink::HTMLTextAreaElement>(self)) {
    text_area->setValueForBinding(ToBlink(value));
    return true;
  }
  return false;
}

template <typename Self>
std::string TextControl<Self>::defaultValue() const {
  const Self& self = static_cast<const Self&>(*this);
  if (auto* text_area = GetAs<blink::HTMLTextAreaElement>(self)) {
    return ToStd(text_area->defaultValue());
  }
  return Attr(self, blink::html_names::kValueAttr);
}

template <typename Self>
void TextControl<Self>::setDefaultValue(std::string_view value) const {
  const Self& self = static_cast<const Self&>(*this);
  if (auto* text_area = GetAs<blink::HTMLTextAreaElement>(self)) {
    text_area->setDefaultValue(ToBlink(value));
    return;
  }
  SetAttr(self, blink::html_names::kValueAttr, value);
}

template <typename Self>
std::string TextControl<Self>::placeholder() const {
  return Attr(static_cast<const Self&>(*this),
              blink::html_names::kPlaceholderAttr);
}

template <typename Self>
void TextControl<Self>::setPlaceholder(std::string_view text) const {
  SetAttr(static_cast<const Self&>(*this), blink::html_names::kPlaceholderAttr,
          text);
}

template <typename Self>
bool TextControl<Self>::readOnly() const {
  return BoolAttr(static_cast<const Self&>(*this),
                  blink::html_names::kReadonlyAttr);
}

template <typename Self>
void TextControl<Self>::setReadOnly(bool readOnly) const {
  SetBoolAttr(static_cast<const Self&>(*this), blink::html_names::kReadonlyAttr,
              readOnly);
}

template <typename Self>
bool TextControl<Self>::required() const {
  return BoolAttr(static_cast<const Self&>(*this),
                  blink::html_names::kRequiredAttr);
}

template <typename Self>
void TextControl<Self>::setRequired(bool required) const {
  SetBoolAttr(static_cast<const Self&>(*this), blink::html_names::kRequiredAttr,
              required);
}

template <typename Self>
void TextControl<Self>::select() const {
  auto* c = GetAs<blink::TextControlElement>(static_cast<const Self&>(*this));
  if (c) {
    c->select();
  }
}

template <typename Self>
std::optional<unsigned> TextControl<Self>::selectionStart() const {
  const Self& self = static_cast<const Self&>(*this);
  if (auto* input = GetAs<blink::HTMLInputElement>(self)) {
    blink::DummyExceptionStateForTesting exception_state;
    return input->selectionStartForBinding(exception_state);
  }
  auto* c = GetAs<blink::TextControlElement>(self);
  return c ? std::optional<unsigned>(c->selectionStart()) : std::nullopt;
}

template <typename Self>
std::optional<unsigned> TextControl<Self>::selectionEnd() const {
  const Self& self = static_cast<const Self&>(*this);
  if (auto* input = GetAs<blink::HTMLInputElement>(self)) {
    blink::DummyExceptionStateForTesting exception_state;
    return input->selectionEndForBinding(exception_state);
  }
  auto* c = GetAs<blink::TextControlElement>(self);
  return c ? std::optional<unsigned>(c->selectionEnd()) : std::nullopt;
}

template <typename Self>
bool TextControl<Self>::setSelectionRange(unsigned start,
                                          unsigned end,
                                          std::string_view direction) const {
  const Self& self = static_cast<const Self&>(*this);
  if (auto* input = GetAs<blink::HTMLInputElement>(self)) {
    blink::DummyExceptionStateForTesting exception_state;
    input->setSelectionRangeForBinding(start, end, ToBlink(direction),
                                       exception_state);
    return !exception_state.HadException();
  }
  auto* c = GetAs<blink::TextControlElement>(self);
  if (!c) {
    return false;
  }
  c->setSelectionRangeForBinding(start, end, ToBlink(direction));
  return true;
}

template <typename Self>
bool TextControl<Self>::setRangeText(std::string_view replacement) const {
  auto* c = GetAs<blink::TextControlElement>(static_cast<const Self&>(*this));
  if (!c) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  c->setRangeText(ToBlink(replacement), exception_state);
  return !exception_state.HadException();
}

template class FormControl<HTMLInputElement>;
template class FormControl<HTMLTextAreaElement>;
template class FormControl<HTMLButtonElement>;
template class FormControl<HTMLSelectElement>;
template class TextControl<HTMLInputElement>;
template class TextControl<HTMLTextAreaElement>;

// Handles -------------------------------------------------------------------------

HTMLInputElement::HTMLInputElement() = default;
HTMLInputElement::~HTMLInputElement() = default;
HTMLInputElement::HTMLInputElement(const HTMLInputElement&) = default;
HTMLInputElement& HTMLInputElement::operator=(const HTMLInputElement&) =
    default;

HTMLTextAreaElement::HTMLTextAreaElement() = default;
HTMLTextAreaElement::~HTMLTextAreaElement() = default;
HTMLTextAreaElement::HTMLTextAreaElement(const HTMLTextAreaElement&) = default;
HTMLTextAreaElement& HTMLTextAreaElement::operator=(
    const HTMLTextAreaElement&) = default;

HTMLButtonElement::HTMLButtonElement() = default;
HTMLButtonElement::~HTMLButtonElement() = default;
HTMLButtonElement::HTMLButtonElement(const HTMLButtonElement&) = default;
HTMLButtonElement& HTMLButtonElement::operator=(const HTMLButtonElement&) =
    default;

HTMLSelectElement::HTMLSelectElement() = default;
HTMLSelectElement::~HTMLSelectElement() = default;
HTMLSelectElement::HTMLSelectElement(const HTMLSelectElement&) = default;
HTMLSelectElement& HTMLSelectElement::operator=(const HTMLSelectElement&) =
    default;

#define KENO_AS(name)                                                \
  template <>                                                        \
  name EventTarget::as<name>() const {                               \
    return Access::Wrap<name>(GetAs<blink::name>(*this));            \
  }
KENO_AS(HTMLInputElement)
KENO_AS(HTMLTextAreaElement)
KENO_AS(HTMLButtonElement)
KENO_AS(HTMLSelectElement)
KENO_AS(HTMLOptionElement)
KENO_AS(HTMLFormElement)
#undef KENO_AS

// HTMLInputElement ------------------------------------------------------------------

void HTMLInputElement::setType(std::string_view type) const {
  SetAttr(*this, blink::html_names::kTypeAttr, type);
}

bool HTMLInputElement::checked() const {
  auto* e = GetAs<blink::HTMLInputElement>(*this);
  return e && e->checkedForBinding();
}

void HTMLInputElement::setChecked(bool checked) const {
  if (auto* e = GetAs<blink::HTMLInputElement>(*this)) {
    e->setCheckedForBinding(checked);
  }
}

bool HTMLInputElement::indeterminate() const {
  auto* e = GetAs<blink::HTMLInputElement>(*this);
  return e && e->indeterminate();
}

void HTMLInputElement::setIndeterminate(bool indeterminate) const {
  if (auto* e = GetAs<blink::HTMLInputElement>(*this)) {
    e->setIndeterminate(indeterminate);
  }
}

double HTMLInputElement::valueAsNumber() const {
  auto* e = GetAs<blink::HTMLInputElement>(*this);
  return e ? e->valueAsNumber() : std::numeric_limits<double>::quiet_NaN();
}

bool HTMLInputElement::setValueAsNumber(double value) const {
  auto* e = GetAs<blink::HTMLInputElement>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->setValueAsNumber(value, exception_state);
  return !exception_state.HadException();
}

std::string HTMLInputElement::min() const {
  return Attr(*this, blink::html_names::kMinAttr);
}

void HTMLInputElement::setMin(std::string_view min) const {
  SetAttr(*this, blink::html_names::kMinAttr, min);
}

std::string HTMLInputElement::max() const {
  return Attr(*this, blink::html_names::kMaxAttr);
}

void HTMLInputElement::setMax(std::string_view max) const {
  SetAttr(*this, blink::html_names::kMaxAttr, max);
}

std::string HTMLInputElement::step() const {
  return Attr(*this, blink::html_names::kStepAttr);
}

void HTMLInputElement::setStep(std::string_view step) const {
  SetAttr(*this, blink::html_names::kStepAttr, step);
}

bool HTMLInputElement::stepUp(int n) const {
  auto* e = GetAs<blink::HTMLInputElement>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->stepUp(n, exception_state);
  return !exception_state.HadException();
}

bool HTMLInputElement::stepDown(int n) const {
  auto* e = GetAs<blink::HTMLInputElement>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->stepDown(n, exception_state);
  return !exception_state.HadException();
}

// HTMLTextAreaElement, HTMLButtonElement ----------------------------------------------

unsigned HTMLTextAreaElement::textLength() const {
  auto* e = GetAs<blink::HTMLTextAreaElement>(*this);
  return e ? e->textLength() : 0;
}

void HTMLButtonElement::setType(std::string_view type) const {
  SetAttr(*this, blink::html_names::kTypeAttr, type);
}

std::string HTMLButtonElement::value() const {
  return Attr(*this, blink::html_names::kValueAttr);
}

void HTMLButtonElement::setValue(std::string_view value) const {
  SetAttr(*this, blink::html_names::kValueAttr, value);
}

// HTMLSelectElement -------------------------------------------------------------------

std::string HTMLSelectElement::value() const {
  auto* e = GetAs<blink::HTMLSelectElement>(*this);
  return e ? ToStd(e->valueForBinding()) : std::string();
}

void HTMLSelectElement::setValue(std::string_view value) const {
  if (auto* e = GetAs<blink::HTMLSelectElement>(*this)) {
    e->setValueForBinding(ToBlink(value));
  }
}

int HTMLSelectElement::selectedIndex() const {
  auto* e = GetAs<blink::HTMLSelectElement>(*this);
  return e ? e->selectedIndex() : -1;
}

void HTMLSelectElement::setSelectedIndex(int index) const {
  if (auto* e = GetAs<blink::HTMLSelectElement>(*this)) {
    e->setSelectedIndex(index);
  }
}

std::vector<HTMLOptionElement> HTMLSelectElement::options() const {
  std::vector<HTMLOptionElement> result;
  if (auto* e = GetAs<blink::HTMLSelectElement>(*this)) {
    blink::HTMLOptionsCollection* options = e->options();
    for (unsigned i = 0; i < options->length(); ++i) {
      result.push_back(Access::Wrap<HTMLOptionElement>(options->item(i)));
    }
  }
  return result;
}

std::vector<HTMLOptionElement> HTMLSelectElement::selectedOptions() const {
  std::vector<HTMLOptionElement> result;
  if (auto* e = GetAs<blink::HTMLSelectElement>(*this)) {
    blink::HTMLCollection* options = e->selectedOptions();
    for (unsigned i = 0; i < options->length(); ++i) {
      result.push_back(Access::Wrap<HTMLOptionElement>(options->item(i)));
    }
  }
  return result;
}

unsigned HTMLSelectElement::length() const {
  auto* e = GetAs<blink::HTMLSelectElement>(*this);
  return e ? e->length() : 0;
}

bool HTMLSelectElement::multiple() const {
  return BoolAttr(*this, blink::html_names::kMultipleAttr);
}

void HTMLSelectElement::setMultiple(bool multiple) const {
  SetBoolAttr(*this, blink::html_names::kMultipleAttr, multiple);
}

bool HTMLSelectElement::required() const {
  return BoolAttr(*this, blink::html_names::kRequiredAttr);
}

void HTMLSelectElement::setRequired(bool required) const {
  SetBoolAttr(*this, blink::html_names::kRequiredAttr, required);
}

// HTMLOptionElement -------------------------------------------------------------------

std::string HTMLOptionElement::value() const {
  auto* e = GetAs<blink::HTMLOptionElement>(*this);
  return e ? ToStd(e->value()) : std::string();
}

void HTMLOptionElement::setValue(std::string_view value) const {
  if (auto* e = GetAs<blink::HTMLOptionElement>(*this)) {
    e->setValue(ToAtomic(value));
  }
}

std::string HTMLOptionElement::text() const {
  auto* e = GetAs<blink::HTMLOptionElement>(*this);
  return e ? ToStd(e->text()) : std::string();
}

void HTMLOptionElement::setText(std::string_view text) const {
  if (auto* e = GetAs<blink::HTMLOptionElement>(*this)) {
    e->setText(ToBlink(text));
  }
}

std::string HTMLOptionElement::label() const {
  auto* e = GetAs<blink::HTMLOptionElement>(*this);
  return e ? ToStd(e->label()) : std::string();
}

int HTMLOptionElement::index() const {
  auto* e = GetAs<blink::HTMLOptionElement>(*this);
  return e ? e->index() : 0;
}

bool HTMLOptionElement::selected() const {
  auto* e = GetAs<blink::HTMLOptionElement>(*this);
  return e && e->selectedForBinding();
}

void HTMLOptionElement::setSelected(bool selected) const {
  if (auto* e = GetAs<blink::HTMLOptionElement>(*this)) {
    e->setSelectedForBinding(selected);
  }
}

bool HTMLOptionElement::disabled() const {
  return BoolAttr(*this, blink::html_names::kDisabledAttr);
}

void HTMLOptionElement::setDisabled(bool disabled) const {
  SetBoolAttr(*this, blink::html_names::kDisabledAttr, disabled);
}

// HTMLFormElement -----------------------------------------------------------------------

std::string HTMLFormElement::name() const {
  return Attr(*this, blink::html_names::kNameAttr);
}

std::vector<Element> HTMLFormElement::elements() const {
  std::vector<Element> result;
  if (auto* e = GetAs<blink::HTMLFormElement>(*this)) {
    blink::HTMLFormControlsCollection* elements = e->elements();
    for (unsigned i = 0; i < elements->length(); ++i) {
      result.push_back(Access::Wrap<Element>(elements->item(i)));
    }
  }
  return result;
}

unsigned HTMLFormElement::length() const {
  auto* e = GetAs<blink::HTMLFormElement>(*this);
  return e ? e->length() : 0;
}

bool HTMLFormElement::requestSubmit() const {
  auto* e = GetAs<blink::HTMLFormElement>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->requestSubmit(exception_state);
  return !exception_state.HadException();
}

bool HTMLFormElement::requestSubmit(const Element& submitter) const {
  auto* e = GetAs<blink::HTMLFormElement>(*this);
  auto* button = GetAs<blink::HTMLElement>(submitter);
  if (!e || !button) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->requestSubmit(button, exception_state);
  return !exception_state.HadException();
}

void HTMLFormElement::submit() const {
  if (auto* e = GetAs<blink::HTMLFormElement>(*this)) {
    e->submitFromJavaScript();
  }
}

void HTMLFormElement::reset() const {
  if (auto* e = GetAs<blink::HTMLFormElement>(*this)) {
    e->reset();
  }
}

bool HTMLFormElement::checkValidity() const {
  auto* e = GetAs<blink::HTMLFormElement>(*this);
  return e && e->checkValidity();
}

bool HTMLFormElement::reportValidity() const {
  auto* e = GetAs<blink::HTMLFormElement>(*this);
  return e && e->reportValidity();
}

}  // namespace keno
