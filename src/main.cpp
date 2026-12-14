#include <Geode/Geode.hpp>
#include <Geode/modify/ColorSelectPopup.hpp>
#include <Geode/ui/TextInput.hpp>
#include <cmath>
#include <algorithm>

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
        float labelLeft = 0.f;
        bool percent = false;
        bool labelPositionSaved = false;
    };

    bool init(EffectGameObject* obj, CCArray* objs, ColorAction* action) {
        if (!ColorSelectPopup::init(obj, objs, action)) {
            return false;
        }

        setupOpacityInput();
        return true;
    }

    void setupOpacityInput() {
        if (!m_opacitySlider || !m_opacityLabel) return;

        auto parent = m_opacityLabel->getParent();
        if (!parent) return;

        auto mod = Mod::get();
        auto f = m_fields.self();

        f->percent = mod->getSettingValue<bool>("use-percent");

        // Save the original left edge of the opacity label
        auto labelSize = m_opacityLabel->getContentSize();
        auto labelPos = m_opacityLabel->getPosition();
        float anchorX = m_opacityLabel->getAnchorPoint().x;

        f->labelLeft = labelPos.x - labelSize.width * anchorX;
        f->labelPositionSaved = true;

        auto input = TextInput::create(
            55.f,
            f->percent ? "0-100" : "0-1",
            "bigFont.fnt"
        );

        if (!input) return;

        input->setCommonFilter(
            f->percent ? CommonFilter::Uint : CommonFilter::Float
        );

        input->setMaxCharCount(f->percent ? 3 : 4);
        input->setScale(0.7f);
        input->setID("opacity-input"_spr);

        float current = m_opacitySlider->getValue();

        input->setString(formatOpacity(current, f->percent), false);

        input->setCallback([this](std::string const& text) {
            this->onOpacityTyped(text);
        });

        parent->addChild(input, 30);

        f->input = input;
        f->lastValue = current;

        updateOpacityInputLayout();

        this->schedule(
            schedule_selector(OpacityColorSelectPopup::syncOpacityInput),
            0.05f
        );
    }

    void updateOpacityInputLayout() {
        auto f = m_fields.self();

        if (!f->input || !m_opacityLabel || !f->labelPositionSaved) {
            return;
        }

        // Keep the original label, but remove its numeric value
        m_opacityLabel->setString("Opacity:");

        auto labelSize = m_opacityLabel->getContentSize();
        float anchorX = m_opacityLabel->getAnchorPoint().x;

        // Preserve the label's original left edge
        float labelCenterX = f->labelLeft + labelSize.width * anchorX;

        auto labelPos = m_opacityLabel->getPosition();
        m_opacityLabel->setPosition(
            ccp(labelCenterX, labelPos.y)
        );

        auto mod = Mod::get();

        float offX = static_cast<float>(
            mod->getSettingValue<int64_t>("offset-x")
        );

        float offY = static_cast<float>(
            mod->getSettingValue<int64_t>("offset-y")
        );

        float inputWidth =
            f->input->getContentSize().width * f->input->getScaleX();

        float gap = 6.f;

        float inputX =
            f->labelLeft +
            labelSize.width +
            gap +
            inputWidth / 2.f +
            offX;

        float inputY = labelPos.y + offY;

        f->input->setPosition(ccp(inputX, inputY));
    }

    void onOpacityTyped(std::string const& text) {
        if (text.empty() || !m_opacitySlider) return;

        auto result = numFromString<float>(text);
        if (!result) return;

        float value = result.unwrap();

        if (m_fields->percent) {
            value /= 100.f;
        }

        value = std::clamp(value, 0.f, 1.f);

        m_fields->lastValue = value;

        m_opacitySlider->setValue(value);
        m_opacitySlider->updateBar();

        if (auto thumb = m_opacitySlider->getThumb()) {
            thumb->activate();
        }

        ColorSelectPopup::updateOpacityLabel();
        updateOpacityInputLayout();
    }

    void sliderChanged(CCObject* sender) {
        ColorSelectPopup::sliderChanged(sender);

        if (!m_fields->input) return;

        float value = m_opacitySlider->getValue();

        m_fields->lastValue = value;

        m_fields->input->setString(
            formatOpacity(value, m_fields->percent),
            false
        );

        updateOpacityInputLayout();
    }

    void syncOpacityInput(float) {
        auto f = m_fields.self();

        if (!f->input || !m_opacitySlider) return;

        float value = m_opacitySlider->getValue();

        if (std::abs(value - f->lastValue) > 0.004f) {
            f->lastValue = value;

            f->input->setString(
                formatOpacity(value, f->percent),
                false
            );

            ColorSelectPopup::updateOpacityLabel();
            updateOpacityInputLayout();
        }
    }
};
