
#include <Geode/Geode.hpp>
#include <Geode/modify/ColorSelectPopup.hpp>
#include <cstdlib>
#include <cmath>

using namespace geode::prelude;

class $modify(OpacityInputPopup, ColorSelectPopup) {
    struct Fields : TextInputDelegate {
        CCTextInputNode* input = nullptr;
        OpacityInputPopup* popup = nullptr;

        void textChanged(CCTextInputNode* node) override {
            if (!popup) return;

            std::string raw = node->getString();

            // Allow incomplete values while typing
            if (raw.empty() || raw == "." ||
                raw == "0." || raw == "1.") {
                return;
            }

            char* end = nullptr;
            float value = std::strtof(raw.c_str(), &end);

            // Validate the complete input
            if (end == raw.c_str() || *end != '\0') return;
            if (!std::isfinite(value)) return;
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

        auto input = CCTextInputNode::create(
            54.0f,
            24.0f,
            "0.50",
            "bigFont.fnt",
            20,
            "goldFont.fnt"
        );

        if (!input) return true;

        input->m_numberInput = true;
        input->m_maxLabelLength = 4;
        input->setAllowedChars("0123456789.");
        input->setString(fmt::format("{:.2f}", m_opacity));

        m_fields->popup = this;
        m_fields->input = input;

        input->setDelegate(m_fields.self());

        auto pos = m_opacitySlider->getPosition();
        input->setPosition(pos + CCPoint(92.0f, 0.0f));

        m_mainLayer->addChild(input, 30);

        return true;
    }

    void sliderChanged(CCObject* sender) {
        ColorSelectPopup::sliderChanged(sender);

        if (m_fields->input) {
            m_fields->input->setString(
                fmt::format("{:.2f}", m_opacity)
            );
        }
    }
};
