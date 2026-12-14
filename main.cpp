#include <Geode/Geode.hpp>
#include <cstdlib>
#include <Geode/modify/ColorSelectPopup.hpp>

using namespace geode::prelude;

class $modify(OpacityInputPopup, ColorSelectPopup) {
    struct Fields : TextInputDelegate {
        CCTextInputNode* input = nullptr;
        OpacityInputPopup* popup = nullptr;

        void textChanged(CCTextInputNode* node) override {
            auto raw = node->getString();
            if (raw.empty() || raw == "." || raw == "0.") return;

            char* end = nullptr;
            float value = std::strtof(raw.c_str(), &end);
            if (end == raw.c_str() || *end != '\0') return;
            if (value < 0.0f || value > 1.0f) return;

            popup->m_opacity = value;
            popup->updateOpacity();
            popup->updateOpacityLabel();

            if (popup->m_opacitySlider) {
                popup->m_opacitySlider->setValue(value);
            }
        }
    };

    bool init(EffectGameObject* object, CCArray* objects, ColorAction* action) {
        if (!ColorSelectPopup::init(object, objects, action)) {
            return false;
        }

        if (!m_opacitySlider) return true;

        m_fields->popup = this;

        auto input = CCTextInputNode::create(
            54.0f, 24.0f,
            "0.50",
            "bigFont.fnt",
            20,
            "goldFont.fnt"
        );
        if (!input) return true;

        input->setDelegate(m_fields.self());
        input->m_numberInput = true;
        input->m_maxLabelLength = 4;
        input->m_valueType = Float;

        std::string allowed = "0123456789.";
        input->setAllowedChars(allowed);
        input->setString(fmt::format("{:.2f}", m_opacity));

        auto pos = m_opacitySlider->getPosition();
        input->setPosition(pos + CCPoint(92.0f, 0.0f));
        m_mainLayer->addChild(input, 30);

        m_fields->input = input;
        return true;
    }

    void sliderChanged(CCObject* sender) {
        ColorSelectPopup::sliderChanged(sender);
        if (m_fields->input) {
            m_fields->input->setString(fmt::format("{:.2f}", m_opacity));
        }
    }
};
