#include <Geode/Geode.hpp>
#include <Geode/modify/ColorSelectPopup.hpp>
#include <Geode/ui/TextInput.hpp>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>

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

// Read string-based offsets and safely convert them to integers.
static float getOffset(std::string const& setting) {
    auto text = Mod::get()->getSettingValue<std::string>(setting);

    if (text.empty()) {
        return 0.f;
    }

    char* end = nullptr;
    long value = std::strtol(text.c_str(), &end, 10);

    if (end == text.c_str() || *end != '\0') {
        return 0.f;
    }

    return static_cast<float>(
        std::clamp(value, -200L, 200L)
    );
}

class $modify(OpacityColorSelectPopup, ColorSelectPopup) {
    struct Fields {
        TextInput* input = nullptr;
        float lastValue = -1.f;
        bool percent = false;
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

        fields->percent =
            Mod::get()->getSettingValue<bool>("use-percent");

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

        if (!fields->input || !m_opacityLabel) {
            return;
        }

        auto parent = fields->input->getParent();

        if (!parent) {
            return;
        }

        m_opacityLabel->setString("Opacity:");

        auto labelSize = m_opacityLabel->getContentSize();
        auto anchor = m_opacityLabel->getAnchorPoint();

        CCPoint labelRight = m_opacityLabel->convertToWorldSpace(
            ccp(
                labelSize.width * (1.f - anchor.x),
                labelSize.height * (0.5f - anchor.y)
            )
        );

        CCPoint localRight = parent->convertToNodeSpace(labelRight);

        float offX = getOffset("offset-x");
        float offY = getOffset("offset-y");

        float inputWidth =
            fields->input->getContentSize().width *
            fields->input->getScaleX();

        constexpr float gap = 6.f;

        float inputX =
            localRight.x +
            gap +
            inputWidth / 2.f +
            offX;

        float inputY = localRight.y + offY;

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

        m_opacity = value;

        updateOpacity();
        updateOpacityLabel();

        m_opacitySlider->setValue(value);
        m_opacitySlider->updateBar();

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
