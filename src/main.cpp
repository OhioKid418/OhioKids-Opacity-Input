#include <Geode/Geode.hpp>
#include <Geode/modify/ColorSelectPopup.hpp>
#include <Geode/modify/SetupOpacityPopup.hpp>
#include <Geode/ui/TextInput.hpp>
#include <cmath>

using namespace geode::prelude;

static std::string formatOpacity(float value, bool percent) {
	if (percent) {
		return fmt::format("{}", static_cast<int>(std::round(value * 100.f)));
	}
	return fmt::format("{:.2f}", value);
}

// Adds a text box next to any opacity slider and keeps both in sync.
class OpacityInputNode : public CCNode {
protected:
	Slider* m_slider = nullptr;
	TextInput* m_input = nullptr;
	float m_lastValue = -1.f;
	bool m_percent = false;

	bool init(Slider* slider) {
		if (!CCNode::init()) return false;
		auto parent = slider->getParent();
		if (!parent) return false;

		m_slider = slider;
		auto mod = Mod::get();
		m_percent = mod->getSettingValue<bool>("use-percent");

		m_input = TextInput::create(55.f, m_percent ? "0-100" : "0-1", "bigFont.fnt");
		m_input->setCommonFilter(m_percent ? CommonFilter::Uint : CommonFilter::Float);
		m_input->setMaxCharCount(m_percent ? 3 : 4);
		m_input->setScale(0.7f);
		m_input->setID("opacity-input"_spr);

		auto offX = static_cast<float>(mod->getSettingValue<int64_t>("offset-x"));
		auto offY = static_cast<float>(mod->getSettingValue<int64_t>("offset-y"));
		m_input->setPosition(slider->getPosition() + ccp(88.f + offX, 24.f + offY));

		m_lastValue = slider->getValue();
		m_input->setString(formatOpacity(m_lastValue, m_percent), false);
		m_input->setCallback([this](std::string const& text) {
			this->onTyped(text);
		});

		parent->addChild(m_input);
		this->scheduleUpdate();
		return true;
	}

	void onTyped(std::string const& text) {
		if (text.empty() || !m_slider) return;
		auto res = numFromString<float>(text);
		if (!res) return;

		float value = res.unwrap();
		if (m_percent) value /= 100.f;
		value = std::clamp(value, 0.f, 1.f);

		m_lastValue = value;
		m_slider->setValue(value);
		m_slider->updateBar();
		// Firing the thumb makes the popup apply the value like a real drag
		if (auto thumb = m_slider->getThumb()) {
			thumb->activate();
		}
	}

	void update(float) override {
		if (!m_slider || !m_input) return;
		float value = m_slider->getValue();
		if (std::abs(value - m_lastValue) > 0.004f) {
			m_lastValue = value;
			m_input->setString(formatOpacity(value, m_percent), false);
		}
	}

public:
	static void attach(Slider* slider) {
		if (!slider || !slider->getParent()) return;
		auto node = new OpacityInputNode();
		if (node->init(slider)) {
			node->autorelease();
			slider->getParent()->addChild(node);
		} else {
			delete node;
		}
	}
};

// Color picker (editor color channels)
class $modify(ColorSelectPopup) {
	bool init(EffectGameObject* obj, CCArray* objs, ColorAction* action) {
		if (!ColorSelectPopup::init(obj, objs, action)) return false;
		OpacityInputNode::attach(m_opacitySlider);
		return true;
	}
};

// Alpha trigger
class $modify(SetupOpacityPopup) {
	bool init(EffectGameObject* obj, CCArray* objs) {
		if (!SetupOpacityPopup::init(obj, objs)) return false;
		OpacityInputNode::attach(m_opacitySlider);
		return true;
	}
};
