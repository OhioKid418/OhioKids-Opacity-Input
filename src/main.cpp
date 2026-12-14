#include <Geode/Geode.hpp>
#include <Geode/modify/ColorSelectPopup.hpp>
#include <Geode/ui/TextInput.hpp>
#include <cmath>

using namespace geode::prelude;

static std::string formatOpacity(float value, bool percent) {
	if (percent) {
		return fmt::format("{}", static_cast<int>(std::round(value * 100.f)));
	}
	return fmt::format("{:.2f}", value);
}

class $modify(OpacityColorSelectPopup, ColorSelectPopup) {
	struct Fields {
		TextInput* input = nullptr;
		float lastValue = -1.f;
		bool percent = false;
	};

	bool init(EffectGameObject* obj, CCArray* objs, ColorAction* action) {
		if (!ColorSelectPopup::init(obj, objs, action)) return false;
		this->setupOpacityInput();
		return true;
	}

	void setupOpacityInput() {
		// Not every color popup has an opacity slider
		if (!m_opacitySlider) return;
		auto parent = m_opacitySlider->getParent();
		if (!parent) return;

		auto mod = Mod::get();
		auto f = m_fields.self();
		f->percent = mod->getSettingValue<bool>("use-percent");

		auto input = TextInput::create(55.f, f->percent ? "0-100" : "0-1", "bigFont.fnt");
		input->setCommonFilter(f->percent ? CommonFilter::Uint : CommonFilter::Float);
		input->setMaxCharCount(f->percent ? 3 : 4);
		input->setScale(0.7f);
		input->setID("opacity-input"_spr);

		auto offX = static_cast<float>(mod->getSettingValue<int64_t>("offset-x"));
		auto offY = static_cast<float>(mod->getSettingValue<int64_t>("offset-y"));
		input->setPosition(m_opacitySlider->getPosition() + ccp(40.f + offX, 20.f + offY));

		float current = m_opacitySlider->getValue();
		input->setString(formatOpacity(current, f->percent), false);
		input->setCallback([this](std::string const& text) {
			this->onOpacityTyped(text);
		});

		parent->addChild(input);
		f->input = input;
		f->lastValue = current;

		// Keep the text box in sync when the slider is dragged
		this->schedule(schedule_selector(OpacityColorSelectPopup::syncOpacityInput), 0.05f);
	}

	void onOpacityTyped(std::string const& text) {
		if (text.empty() || !m_opacitySlider) return;
		auto res = numFromString<float>(text);
		if (!res) return;

		float value = res.unwrap();
		if (m_fields->percent) value /= 100.f;
		value = std::clamp(value, 0.f, 1.f);

		m_fields->lastValue = value;
		m_opacitySlider->setValue(value);
		m_opacitySlider->updateBar();
		// Firing the thumb makes the popup apply the new opacity just like a drag would
		if (auto thumb = m_opacitySlider->getThumb()) {
			thumb->activate();
		}
	}

	void syncOpacityInput(float) {
		auto f = m_fields.self();
		if (!f->input || !m_opacitySlider) return;

		float value = m_opacitySlider->getValue();
		if (std::abs(value - f->lastValue) > 0.004f) {
			f->lastValue = value;
			f->input->setString(formatOpacity(value, f->percent), false);
		}
	}
};
