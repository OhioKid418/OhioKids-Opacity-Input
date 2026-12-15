
#include <Geode/Geode.hpp>
#include <Geode/modify/ColorSelectPopup.hpp>
#include <Geode/ui/TextInput.hpp>

#include <algorithm>
#include <cmath>

using namespace geode::prelude;

static std::string formatOpacity(float value, bool percent) {
    if (percent) {
        return fmt::format(
            "{}",
            static_cast<int>(std::round(value * 100.f))
        );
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

    bool init(
        EffectGameObject* obj,
        CCArray* objs,
        ColorAction* action
    ) {
        if (!ColorSelectPopup::init(obj, objs, action)) {
            return false;
        }

        setupOpacityInput();
        return true;
    }

    void setupOpacityInput() {
        if (!m_opacitySlider || !m_opacityLabel) {
            return;
        }

        auto parent = m_opacityLabel->getParent();
        if (!parent) {
            return;
        }

        auto fields = m_fields.self();
        auto mod = Mod::get();

        fields->percent =
            mod->getSettingValue<bool>("use-percent");

        // Save the original left edge of the label.
        auto labelSize = m_opacityLabel->getContentSize();
        auto labelPos = m_opacityLabel->getPosition();

        fields->labelLeft =
            labelPos.x -
            labelSize.width * m_opacityLabel->getAnchorPoint().x;

        fields->labelPositionSaved = true;

        auto input = TextInput::create(
            55.f,
            fields->percent ? "0-100" : "0-1",
            "bigFont.fnt"
        );

        if (!input) {
            return;
        }

        input->setCommonFilter(
            fields->percent
                ? CommonFilter::Uint
                : CommonFilter::Float
        );

        input->setMaxCharCount(
            fields->percent ? 3 : 4
        );

        input->setScale(0.7f);

        // Explicitly center the input so its position
        // matches the layout calculation below.
        input->setAnchorPoint(ccp(0.5f, 0.5f));

        input->setID("opacity-input"_spr);

        float current = m_opacitySlider->getValue();

        input->setString(
            formatOpacity(current, fields->percent),
            false
        );

        input->setCallback([this](std::string const& text) {
            onOpacityTyped(text);
        });

        parent->addChild(input, 30);

        fields->input = input;
        fields->lastValue = current;

        updateOpacityInputLayout();

        schedule(
            schedule_selector(
                OpacityColorSelectPopup::syncOpacityInput
            ),
            0.05f
        );
    }

    void updateOpacityInputLayout() {
        auto fields = m_fields.self();

        if (
            !fields->input ||
            !m_opacityLabel ||
            !fields->labelPositionSaved
        ) {
            return;
        }

        // Keep only the label text.
        m_opacityLabel->setString("Opacity:");

        auto labelSize = m_opacityLabel->getContentSize();
        auto labelPos = m_opacityLabel->getPosition();

        float anchorX =
            m_opacityLabel->getAnchorPoint().x;

        // Preserve the original left edge.
        float labelCenterX =
            fields->labelLeft +
            labelSize.width * anchorX;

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
            fields->input->getContentSize().width *
            fields->input->getScaleX();

        constexpr float gap = 6.f;

        // Place the centered input immediately after the label.
        float inputX =
            fields->labelLeft +
            labelSize.width +
            gap +
            inputWidth / 2.f +
            offX;

        float inputY = labelPos.y + offY;

        fields->input->setPosition(
            ccp(inputX, inputY)
        );
    }

    void onOpacityTyped(std::string const& text) {
        if (text.empty() || !m_opacitySlider) {
            return;
        }

        auto result = numFromString<float>(text);

        if (!result) {
            return;
        }

        float value = result.unwrap();

        if (m_fields->percent) {
            value /= 100.f;
        }

        value = std::clamp(value, 0.f, 1.f);

        // Store the exact typed value in the popup.
        m_opacity = value;

        // Apply the exact opacity to the selected color.
        updateOpacity();
        updateOpacityLabel();

        // Update the slider visually without activating
        // its thumb, which can cause unwanted snapping.
        m_opacitySlider->setValue(value);
        m_opacitySlider->updateBar();

        // Remember the slider's actual visual value so
        // the sync loop doesn't overwrite the typed value.
        m_fields->lastValue =
            m_opacitySlider->getValue();

        updateOpacityInputLayout();
    }

    void sliderChanged(CCObject* sender) {
        ColorSelectPopup::sliderChanged(sender);

        auto fields = m_fields.self();

        if (!fields->input || !m_opacitySlider) {
            return;
        }

        float value = m_opacitySlider->getValue();

        fields->lastValue = value;

        fields->input->setString(
            formatOpacity(value, fields->percent),
            false
        );

        updateOpacityInputLayout();
    }

    void syncOpacityInput(float) {
        auto fields = m_fields.self();

        if (!fields->input || !m_opacitySlider) {
            return;
        }

        float value = m_opacitySlider->getValue();

        if (std::abs(value - fields->lastValue) > 0.004f) {
            fields->lastValue = value;

            fields->input->setString(
                formatOpacity(value, fields->percent),
                false
            );

            updateOpacityInputLayout();
        }
    }
};
