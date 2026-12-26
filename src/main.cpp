#include <Geode/Geode.hpp>
#include <Geode/modify/ColorSelectPopup.hpp>
#include <Geode/modify/SetupOpacityPopup.hpp>
#include <Geode/ui/TextInput.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

using namespace geode::prelude;

// ============================================================
// SHARED HELPERS
// ============================================================

static std::string formatOpacity(float value, bool percent) {
    if (percent) {
        return std::to_string(
            static_cast<int>(std::round(value * 100.f))
        );
    }

    char buffer[16];
    std::snprintf(buffer, sizeof(buffer), "%.2f", value);
    return buffer;
}

static float parseOpacity(
    std::string const& text,
    bool percent,
    float fallback
) {
    char* end = nullptr;
    float value = std::strtof(text.c_str(), &end);

    if (
        end == text.c_str() ||
        *end != '\0' ||
        !std::isfinite(value)
    ) {
        return fallback;
    }

    if (percent) {
        value /= 100.f;
    }

    return std::clamp(value, 0.f, 1.f);
}

static bool usePercent() {
    return Mod::get()->getSettingValue<bool>("use-percent");
}

// ============================================================
// REGULAR COLOR PICKER
// ============================================================

class $modify(OpacityColorSelectPopup, ColorSelectPopup) {
    struct Fields {
        TextInput* opacityInput = nullptr;
        bool updatingInput = false;
    };

    bool init(
        EffectGameObject* object,
        CCArray* array,
        ColorAction* action
    ) {
        if (!ColorSelectPopup::init(object, array, action)) {
            return false;
        }

        this->createOpacityInput();
        return true;
    }

    void createOpacityInput() {
        auto input = TextInput::create(55.f, "Opacity");
        if (!input) return;

        input->setID("opacify-opacity-input");
        input->setCommonFilter(CommonFilter::UFloat);
        input->setNumericMode(true);
        input->setMaxCharCount(6);

        input->setString(formatOpacity(m_opacity, usePercent()));

        input->setEnterCallback(
            [this](std::string const& value) {
                if (m_fields->updatingInput) return;
                if (!m_opacitySlider) return;
                if (!m_opacitySlider->m_touchLogic) return;
                if (!m_opacitySlider->m_touchLogic->m_thumb) return;

                float opacity = parseOpacity(
                    value,
                    usePercent(),
                    m_opacity
                );

                m_opacitySlider->setValue(opacity);
                m_opacitySlider->updateBar();

                this->sliderChanged(
                    m_opacitySlider->m_touchLogic->m_thumb
                );

                this->syncOpacityInput();
            }
        );

        m_fields->opacityInput = input;

        if (m_opacityLabel && m_mainLayer) {
            auto pos = m_opacityLabel->getPosition();

            input->setPosition({
                pos.x + m_opacityLabel->getContentWidth() / 2.f + 35.f,
                pos.y
            });

            m_mainLayer->addChild(input);
        }
    }

    void sliderChanged(CCObject* sender) {
        ColorSelectPopup::sliderChanged(sender);
        this->syncOpacityInput();
    }

    void syncOpacityInput() {
        if (!m_fields->opacityInput) return;

        m_fields->updatingInput = true;

        m_fields->opacityInput->setString(
            formatOpacity(m_opacity, usePercent())
        );

        m_fields->updatingInput = false;
    }
};

// ============================================================
// ALPHA TRIGGER
// ============================================================

class $modify(OpacifyAlphaPopup, SetupOpacityPopup) {
    struct Fields {
        CCLabelBMFont* newOpacityLabel = nullptr;
        TextInput* opacityInput = nullptr;
    };

    bool init(EffectGameObject* object, CCArray* array) {
        if (!SetupOpacityPopup::init(object, array)) {
            return false;
        }

        if (!m_opacityLabel || !m_fadeTimeInput || !m_opacitySlider) {
            return true;
        }

        // Hide the original opacity label.
        m_opacityLabel->setOpacity(0);

        // Create a replacement label.
        m_fields->newOpacityLabel =
            CCLabelBMFont::create("Opacity:", "goldFont.fnt");

        m_fields->newOpacityLabel->setScale(0.7f);
        m_fields->newOpacityLabel->setPosition(
            m_opacityLabel->getPosition()
        );
        m_fields->newOpacityLabel->setAnchorPoint({1.f, 0.5f});

        m_mainLayer->addChild(m_fields->newOpacityLabel);

        // Create the opacity input.
        auto input = TextInput::create(70.f, "");
        if (!input) return true;

        input->setID("opacify-alpha-opacity-input");
        input->setZOrder(-1);

        // Align horizontally with the existing Fade Time input.
        // Align vertically with the original Opacity label.
        input->setPosition(
            m_fadeTimeInput->getPositionX(),
            m_opacityLabel->getPositionY()
        );

        input->setCommonFilter(CommonFilter::Float);
        input->setNumericMode(true);
        input->setMaxCharCount(8);

        input->setString(
            formatOpacity(m_opacity, usePercent())
        );

        // Apply changes as the user types.
        input->setCallback([this](std::string const& text) {
            auto result = utils::numFromString<float>(text);

            if (!result.isOk()) {
                return;
            }

            float value = result.unwrap();

            if (!std::isfinite(value)) {
                return;
            }

            if (usePercent()) {
                value /= 100.f;
            }

            m_opacity = std::clamp(value, 0.f, 1.f);

            // Update the actual selected trigger objects.
            updateOpacity();

            // Synchronize the original slider.
            m_opacitySlider->setValue(m_opacity);
        });

        m_fields->opacityInput = input;
        m_mainLayer->addChild(input);

        return true;
    }

    // Keep the textbox synchronized with slider changes.
    void updateOpacityLabel() {
        if (!m_fields->opacityInput) {
            SetupOpacityPopup::updateOpacityLabel();
            return;
        }

        m_fields->opacityInput->setString(
            formatOpacity(m_opacity, usePercent())
        );
    }
};
