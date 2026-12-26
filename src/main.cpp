#include <Geode/Geode.hpp>
#include <Geode/modify/ColorSelectPopup.hpp>
#include <Geode/modify/SetupOpacityPopup.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

// Format opacity as either a percentage or decimal.
static std::string formatOpacity(float value, bool percent) {
    if (percent) {
        return std::to_string(
            static_cast<int>(std::round(value * 100.f))
        );
    }

    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%.2f", value);
    return buffer;
}

// Parse opacity input safely.
static float parseOpacity(const std::string& text, bool percent) {
    try {
        float value = std::stof(text);

        if (percent) {
            value /= 100.f;
        }

        return std::clamp(value, 0.f, 1.f);
    } catch (...) {
        return 1.f;
    }
}

// ============================================================
// REGULAR COLOR PICKER
// ============================================================

class $modify(OpacityColorSelectPopup, ColorSelectPopup) {
    struct Fields {
        TextInput* opacityInput = nullptr;
        bool updatingInput = false;
    };

    bool init(EffectGameObject* object, CCArray* array, ColorAction* action) {
        if (!ColorSelectPopup::init(object, array, action)) {
            return false;
        }

        this->createOpacityInput();
        return true;
    }

    void createOpacityInput() {
        bool percent = Mod::get()->getSettingValue<bool>("use-percent");

        auto input = TextInput::create(55.f, "Opacity");
        input->setID("opacify-opacity-input");
        input->setString(
            formatOpacity(m_opacity, percent)
        );
        input->setCallback([this, percent](const std::string& value) {
            if (m_fields->updatingInput) return;

            float opacity = parseOpacity(value, percent);

            m_opacity = opacity;
            updateOpacity();
            updateOpacityLabel();

            if (m_opacitySlider) {
                m_opacitySlider->setValue(opacity);
                m_opacitySlider->updateBar();
            }
        });

        m_fields->opacityInput = input;

        if (m_opacityLabel) {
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

        bool percent = Mod::get()->getSettingValue<bool>("use-percent");

        m_fields->updatingInput = true;
        m_fields->opacityInput->setString(
            formatOpacity(m_opacity, percent)
        );
        m_fields->updatingInput = false;
    }
};

// ============================================================
// ALPHA TRIGGER
// ============================================================

class $modify(OpacifyAlphaPopup, SetupOpacityPopup) {
    struct Fields {
        TextInput* opacityInput = nullptr;
        bool updatingInput = false;
    };

    bool init(EffectGameObject* object, CCArray* array) {
        if (!SetupOpacityPopup::init(object, array)) {
            return false;
        }

        this->createOpacityInput();
        return true;
    }

    void createOpacityInput() {
        bool percent = Mod::get()->getSettingValue<bool>("use-percent");

        auto input = TextInput::create(55.f, "Opacity");
        input->setID("opacify-alpha-opacity-input");

        input->setString(
            formatOpacity(m_opacity, percent)
        );

        input->setCallback([this, percent](const std::string& value) {
            if (m_fields->updatingInput) return;

            float opacity = parseOpacity(value, percent);

            if (m_opacitySlider) {
                m_opacitySlider->setValue(opacity);
                m_opacitySlider->updateBar();

                // Update the popup using its normal slider callback.
                this->sliderChanged(m_opacitySlider);
            }

            this->syncOpacityInput();
        });

        m_fields->opacityInput = input;

        if (m_opacityLabel) {
            auto pos = m_opacityLabel->getPosition();

            input->setPosition({
                pos.x + m_opacityLabel->getContentWidth() / 2.f + 35.f,
                pos.y
            });

            m_mainLayer->addChild(input);
        }
    }

    void sliderChanged(CCObject* sender) {
        SetupOpacityPopup::sliderChanged(sender);
        this->syncOpacityInput();
    }

    void syncOpacityInput() {
        if (!m_fields->opacityInput) return;

        bool percent = Mod::get()->getSettingValue<bool>("use-percent");

        m_fields->updatingInput = true;
        m_fields->opacityInput->setString(
            formatOpacity(m_opacity, percent)
        );
        m_fields->updatingInput = false;
    }
};
