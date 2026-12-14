
#include <Geode/Geode.hpp>
#include <Geode/modify/ColorSelectPopup.hpp>
#include <cstdlib>
#include <cmath>

using namespace geode::prelude;

class $modify(OpacityInputPopup, ColorSelectPopup) {
    struct Fields {
        CCTextInputNode* opacityInput = nullptr;
    };

    bool init(
        EffectGameObject* object,
        CCArray* objects,
        ColorAction* action
    ) {
        if (!ColorSelectPopup::init(object, objects, action))
            return false;

        if (!m_opacitySlider || !m_opacityLabel)
            return true;

        auto input = CCTextInputNode::create(
            55.f,
            24.f,
            "0.50",
            "bigFont.fnt",
            20,
            "goldFont.fnt"
        );

        if (!input)
            return true;

        input->setAllowedChars("0123456789.");
        input->setString(fmt::format("{:.2f}", m_opacity));
        input->setDelegate(this);

        auto pos = m_opacityLabel->getPosition();
        input->setPosition(pos + CCPoint(100.f, 0.f));

        m_mainLayer->addChild(input, 30);
        m_fields->opacityInput = input;

        return true;
    }

    void textChanged(CCTextInputNode* node) {
        if (node != m_fields->opacityInput) {
            ColorSelectPopup::textChanged(node);
            return;
        }

        auto raw = node->getString();

        if (raw.empty() || raw == "." ||
            raw == "0." || raw == "1.")
            return;

        char* end = nullptr;
        float value = std::strtof(raw.c_str(), &end);

        if (end == raw.c_str() || *end != '\0')
            return;

        if (!std::isfinite(value) ||
            value < 0.f || value > 1.f)
            return;

        m_opacity = value;
        m_opacitySlider->setValue(value);

        updateOpacity();
        updateOpacityLabel();
    }

    void sliderChanged(CCObject* sender) {
        ColorSelectPopup::sliderChanged(sender);

        if (m_fields->opacityInput) {
            m_fields->opacityInput->setString(
                fmt::format("{:.2f}", m_opacity)
            );
        }
    }
};
