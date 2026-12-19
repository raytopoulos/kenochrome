// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Implementation of KenoApi.h's animations.
//
// Blink's element.animate() takes a JavaScript object. animate() here does the
// same steps (EffectInput::Convert and KeyframeEffect::Create) from C++ values.

#include <cmath>
#include <utility>

#include "kenochrome/api/keno_page.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_animation_play_state.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_fill_mode.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_get_animations_options.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_keyframe_animation_options.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_playback_direction.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_replace_state.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_union_cssnumericvalue_double.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_union_cssnumericvalue_string_unrestricteddouble.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_union_keyframeanimationoptions_unrestricteddouble.h"
#include "third_party/blink/renderer/core/animation/animation.h"
#include "third_party/blink/renderer/core/animation/animation_input_helpers.h"
#include "third_party/blink/renderer/core/animation/css/css_animations.h"
#include "third_party/blink/renderer/core/animation/document_timeline.h"
#include "third_party/blink/renderer/core/animation/keyframe_effect.h"
#include "third_party/blink/renderer/core/animation/keyframe_effect_model.h"
#include "third_party/blink/renderer/core/animation/string_keyframe.h"
#include "third_party/blink/renderer/core/animation/timing_input.h"
#include "third_party/blink/renderer/core/css/css_style_sheet.h"
#include "third_party/blink/renderer/core/css/properties/css_property.h"
#include "third_party/blink/renderer/core/css/style_sheet_contents.h"
#include "third_party/blink/renderer/core/dom/document.h"
#include "third_party/blink/renderer/core/event_target_names.h"
#include "third_party/blink/renderer/core/style/computed_style.h"

namespace keno {

using internal::Access;
using internal::GetAs;
using internal::ToAtomic;
using internal::ToBlink;
using internal::ToStd;

// Keyframe ----------------------------------------------------------------------

Keyframe::Keyframe(std::initializer_list<Properties::value_type> properties,
                   const KeyframeOptions& options)
    : Keyframe(Properties(properties), options) {}

Keyframe::Keyframe(Properties properties, const KeyframeOptions& options)
    : properties_(std::move(properties)),
      offset_(options.offset),
      easing_(options.easing),
      composite_(options.composite) {}

Keyframe::~Keyframe() = default;
Keyframe::Keyframe(const Keyframe&) = default;
Keyframe& Keyframe::operator=(const Keyframe&) = default;

// animate() ---------------------------------------------------------------------

namespace {

// Nothing for an unknown name.
std::optional<blink::EffectModel::CompositeOperation> ToComposite(
    std::string_view name) {
  if (name == "replace") {
    return blink::EffectModel::kCompositeReplace;
  }
  if (name == "add") {
    return blink::EffectModel::kCompositeAdd;
  }
  if (name == "accumulate") {
    return blink::EffectModel::kCompositeAccumulate;
  }
  return std::nullopt;
}

// The name JavaScript uses in a keyframe: background-color is backgroundColor.
std::string ToKeyframeName(const std::string& name) {
  if (name.starts_with("--")) {
    return name;  // a custom property
  }
  if (name == "float") {
    return "cssFloat";
  }
  if (name == "offset") {
    return "cssOffset";
  }
  std::string result;
  for (size_t i = 0; i < name.size(); ++i) {
    char next = i + 1 < name.size() ? name[i + 1] : '\0';
    if (i > 0 && name[i] == '-' && next >= 'a' && next <= 'z') {
      result += static_cast<char>(next - 'a' + 'A');
      ++i;
    } else {
      result += name[i];
    }
  }
  return result;
}

// As in JavaScript, unknown properties and invalid values are ignored.
void SetKeyframeProperty(blink::StringKeyframe& keyframe,
                         const std::string& name,
                         const std::string& value,
                         blink::Document& document) {
  blink::String property = ToBlink(ToKeyframeName(name));
  if (property.empty()) {
    return;
  }
  blink::CSSPropertyID id =
      blink::AnimationInputHelpers::KeyframeAttributeToCSSProperty(property,
                                                                   document);
  if (id == blink::CSSPropertyID::kInvalid ||
      blink::CSSAnimations::IsAnimationAffectingProperty(
          blink::CSSProperty::Get(id))) {
    return;
  }
  blink::SecureContextMode mode =
      document.GetExecutionContext()->GetSecureContextMode();
  blink::StyleSheetContents* sheet = document.ElementSheet().Contents();
  if (id == blink::CSSPropertyID::kVariable) {
    keyframe.SetCSSPropertyValue(blink::AtomicString(property), ToBlink(value),
                                 mode, sheet);
  } else {
    keyframe.SetCSSPropertyValue(id, ToBlink(value), mode, sheet);
  }
}

// False where JavaScript throws.
bool ToBlinkKeyframes(const std::vector<Keyframe>& keyframes,
                      blink::Element& element,
                      blink::StringKeyframeVector* out) {
  blink::Document& document = element.GetDocument();
  const blink::ComputedStyle* style = element.GetComputedStyle();
  blink::WritingDirectionMode writing_direction =
      style ? style->GetWritingDirection()
            : blink::WritingDirectionMode(blink::WritingMode::kHorizontalTb,
                                          blink::TextDirection::kLtr);
  double previous_offset = 0;
  for (const Keyframe& keyframe : keyframes) {
    auto* result = blink::MakeGarbageCollected<blink::StringKeyframe>();
    if (keyframe.offset()) {
      double offset = *keyframe.offset();
      // Also false for NaN.
      if (!(offset >= previous_offset && offset <= 1)) {
        return false;
      }
      previous_offset = offset;
      result->SetOffset(offset);
    }
    for (const auto& [name, value] : keyframe.properties()) {
      SetKeyframeProperty(*result, name, value, document);
    }
    if (keyframe.composite() != "auto") {
      auto composite = ToComposite(keyframe.composite());
      if (!composite) {
        return false;
      }
      result->SetComposite(*composite);
    }
    blink::DummyExceptionStateForTesting exception_state;
    scoped_refptr<blink::TimingFunction> easing =
        blink::AnimationInputHelpers::ParseTimingFunction(
            ToBlink(keyframe.easing()), &document, exception_state);
    if (!easing) {
      return false;
    }
    result->SetEasing(std::move(easing));
    result->SetLogicalPropertyResolutionContext(writing_direction);
    out->push_back(result);
  }
  return true;
}

// Null for invalid options.
blink::KeyframeAnimationOptions* ToBlinkOptions(
    const KeyframeAnimationOptions& options) {
  auto fill = blink::V8FillMode::Create(ToBlink(options.fill));
  auto direction =
      blink::V8PlaybackDirection::Create(ToBlink(options.direction));
  if (!fill || !direction || !std::isfinite(options.delay) ||
      !std::isfinite(options.endDelay) ||
      !std::isfinite(options.iterationStart)) {
    return nullptr;
  }
  auto* result = blink::KeyframeAnimationOptions::Create();
  result->setDuration(
      blink::MakeGarbageCollected<
          blink::V8UnionCSSNumericValueOrStringOrUnrestrictedDouble>(
          options.duration));
  result->setDelay(
      blink::MakeGarbageCollected<blink::V8UnionCSSNumericValueOrDouble>(
          options.delay));
  result->setEndDelay(
      blink::MakeGarbageCollected<blink::V8UnionCSSNumericValueOrDouble>(
          options.endDelay));
  result->setIterations(options.iterations);
  result->setIterationStart(options.iterationStart);
  result->setEasing(ToBlink(options.easing));
  result->setFill(*fill);
  result->setDirection(*direction);
  return result;
}

}  // namespace

Animation Element::animate(const std::vector<Keyframe>& keyframes,
                           const KeyframeAnimationOptions& options) const {
  auto* self = GetAs<blink::Element>(*this);
  blink::Element* e = self ? self->GetAnimationTarget() : nullptr;
  auto composite = ToComposite(options.composite);
  blink::KeyframeAnimationOptions* blink_options = ToBlinkOptions(options);
  if (!e || !e->GetExecutionContext() || !composite || !blink_options) {
    return Animation();
  }
  blink::StringKeyframeVector blink_keyframes;
  if (!ToBlinkKeyframes(keyframes, *e, &blink_keyframes)) {
    return Animation();
  }
  blink::DummyExceptionStateForTesting exception_state;
  blink::Timing timing = blink::TimingInput::Convert(
      blink::MakeGarbageCollected<
          blink::V8UnionKeyframeAnimationOptionsOrUnrestrictedDouble>(
          blink_options),
      &e->GetDocument(), exception_state);
  if (exception_state.HadException()) {
    return Animation();
  }
  auto* model = blink::MakeGarbageCollected<blink::StringKeyframeEffectModel>(
      blink_keyframes, *composite, blink::LinearTimingFunction::Shared());
  auto* effect =
      blink::MakeGarbageCollected<blink::KeyframeEffect>(e, model, timing);
  blink::Animation* animation =
      e->GetDocument().Timeline().Play(effect, exception_state);
  if (!animation || exception_state.HadException()) {
    return Animation();
  }
  animation->setId(ToBlink(options.id));
  return Access::Wrap<Animation>(animation);
}

Animation Element::animate(const std::vector<Keyframe>& keyframes,
                           double duration) const {
  return animate(keyframes, KeyframeAnimationOptions{.duration = duration});
}

std::vector<Animation> Element::getAnimations(bool subtree) const {
  std::vector<Animation> result;
  if (auto* e = GetAs<blink::Element>(*this)) {
    auto* options = blink::GetAnimationsOptions::Create();
    options->setSubtree(subtree);
    for (const auto& animation : e->getAnimations(options)) {
      result.push_back(Access::Wrap<Animation>(animation.Get()));
    }
  }
  return result;
}

// Animation ---------------------------------------------------------------------

namespace {

blink::Animation* GetAnimation(const EventTarget& handle) {
  blink::EventTarget* target = Access::Get(handle);
  bool ok = target &&
            target->InterfaceName() == blink::event_target_names::kAnimation;
  return ok ? static_cast<blink::Animation*>(target) : nullptr;
}

// Calls a method that takes an ExceptionState last. False if it threw.
template <typename Method, typename... Args>
bool Try(const EventTarget& handle, Method method, Args... args) {
  blink::Animation* a = GetAnimation(handle);
  if (!a) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  (a->*method)(args..., exception_state);
  return !exception_state.HadException();
}

}  // namespace

template <>
Animation EventTarget::as<Animation>() const {
  return Access::Wrap<Animation>(GetAnimation(*this));
}

std::string Animation::id() const {
  blink::Animation* a = GetAnimation(*this);
  return a ? ToStd(a->id()) : std::string();
}

void Animation::setId(std::string_view id) const {
  if (blink::Animation* a = GetAnimation(*this)) {
    a->setId(ToBlink(id));
  }
}

std::string Animation::playState() const {
  blink::Animation* a = GetAnimation(*this);
  return a ? ToStd(a->playState().AsString()) : std::string();
}

bool Animation::pending() const {
  blink::Animation* a = GetAnimation(*this);
  return a && a->pending();
}

std::optional<double> Animation::currentTime() const {
  blink::Animation* a = GetAnimation(*this);
  // Null when idle; a percentage for scroll-driven animations.
  blink::V8CSSNumberish* time = a ? a->currentTime() : nullptr;
  if (!time || !time->IsDouble()) {
    return std::nullopt;
  }
  return time->GetAsDouble();
}

bool Animation::setCurrentTime(double time) const {
  return std::isfinite(time) &&
         Try(*this, &blink::Animation::setCurrentTime,
             blink::MakeGarbageCollected<blink::V8CSSNumberish>(time));
}

double Animation::playbackRate() const {
  blink::Animation* a = GetAnimation(*this);
  return a ? a->playbackRate() : 0;
}

bool Animation::setPlaybackRate(double rate) const {
  return std::isfinite(rate) &&
         Try(*this, &blink::Animation::setPlaybackRate, rate);
}

bool Animation::updatePlaybackRate(double rate) const {
  return std::isfinite(rate) &&
         Try(*this, &blink::Animation::updatePlaybackRate, rate);
}

bool Animation::play() const {
  return Try(*this, &blink::Animation::play);
}

bool Animation::pause() const {
  return Try(*this, &blink::Animation::pause);
}

bool Animation::reverse() const {
  return Try(*this, &blink::Animation::reverse);
}

bool Animation::finish() const {
  return Try(*this, &blink::Animation::finish);
}

void Animation::cancel() const {
  if (blink::Animation* a = GetAnimation(*this)) {
    a->cancel();
  }
}

bool Animation::commitStyles() const {
  return Try(*this, &blink::Animation::commitStyles);
}

void Animation::persist() const {
  if (blink::Animation* a = GetAnimation(*this)) {
    a->persist();
  }
}

std::string Animation::replaceState() const {
  blink::Animation* a = GetAnimation(*this);
  return a ? ToStd(a->replaceState().AsString()) : std::string();
}

}  // namespace keno
