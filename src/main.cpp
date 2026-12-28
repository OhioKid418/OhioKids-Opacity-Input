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

// Adds a text box where the gold opacity number used to be and keeps it synced with the slider.
class OpacityInputNode : public CCNode {
protected:
	Slider* m_slider = nullptr;
	CCLabelBMFont* m_label = nullptr;
	TextInput* m_input = nullptr;
	float m_lastValue = -1.f;
	float m_offX = 0.f;
	float m_offY = 0.f;
	bool m_percent = false;

	static CCLabelBMFont* findOpacityLabel(CCNode* parent) {
		for (auto child : CCArrayExt<CCNode*>(parent->getChildren())) {
			if (auto label = typeinfo_cast<CCLabelBMFont*>(child)) {
				std::string text = label->getString();
				if (text.rfind("Opacity", 0) == 0) return label;
			}
		}
		return nullptr;
	}

	bool init(Slider* slider) {
		if (!CCNode::init()) return false;
		auto parent = slider->getParent();
		if (!parent) return false;

		m_slider = slider;
		auto mod = Mod::get();
		m_percent = mod->getSettingValue<bool>("use-percent");
		m_offX = static_cast<float>(mod->getSettingValue<int64_t>("offset-x"));
		m_offY = static_cast<float>(mod->getSettingValue<int64_t>("offset-y"));

		m_input = TextInput::create(55.f, m_percent ? "0-100" : "0-1", "bigFont.fnt");
		m_input->setCommonFilter(m_percent ? CommonFilter::Uint : CommonFilter::Float);
		m_input->setMaxCharCount(m_percent ? 3 : 4);
		m_input->setScale(0.7f);
		m_input->setID("opacity-input"_spr);

		m_lastValue = slider->getValue();
		m_input->setString(formatOpacity(m_lastValue, m_percent), false);
		m_input->setCallback([this](std::string const& text) {
			this->onTyped(text);
		});

		// Find the "Opacity: 1.00" label and keep only "Opacity:" so the box replaces the number
		m_label = findOpacityLabel(parent);
		if (m_label) {
			float width = m_label->getScaledContentSize().width;
			float left = m_label->getPositionX() - width * m_label->getAnchorPoint().x;
			m_label->setAnchorPoint({0.f, m_label->getAnchorPoint().y});
			m_label->setPositionX(left);
			m_label->setString("Opacity:");
		}

		this->placeInput();
		parent->addChild(m_input);
		this->schedule(schedule_selector(OpacityInputNode::tick), 0.05f);
		return true;
	}

	void placeInput() {
		if (m_label) {
			float right = m_label->getPositionX() + m_label->getScaledContentSize().width;
			float half = m_input->getScaledContentSize().width / 2.f;
			m_input->setPosition({right + 6.f + half + m_offX, m_label->getPositionY() + m_offY});
		} else {
			// Fallback if the label can't be found: above the slider's right side
			m_input->setPosition(m_slider->getPosition() + ccp(88.f + m_offX, 24.f + m_offY));
		}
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

	void tick(float) {
		if (!m_slider || !m_input) return;

		// The popup rewrites the label to "Opacity: x.xx" on every change, so cut it back
		if (m_label && std::string(m_label->getString()) != "Opacity:") {
			m_label->setString("Opacity:");
			this->placeInput();
		}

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

// Color picker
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
