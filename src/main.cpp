#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <string>

using namespace geode::prelude;

namespace {

// Вычисляет целевой множитель скорости:
// - slow_2x_orange_left: две оранжевые стрелки влево (<<) -> в 2 раза медленнее (0.5x)
// - fast_5x_purple_right: пять фиолетовых стрелок вправо (>>>>>) -> в 5 раз быстрее (5.0x)
float resolveSpeedMultiplier() {
    auto mode = Mod::get()->getSettingValue<std::string>("speed_mode");
    float custom = static_cast<float>(
        Mod::get()->getSettingValue<double>("custom_multiplier")
    );

    if (mode == "slow_2x_orange_left") {
        return 0.5f;
    }
    if (mode == "fast_5x_purple_right") {
        return 5.0f;
    }
    return std::clamp(custom, 0.1f, 10.0f);
}

} // namespace

class $modify(SpeedArrowsPlayLayer, PlayLayer) {
    struct Fields {
        float m_baseTimeScale = 1.0f;
        bool m_hasBaseScale = false;
    };

    void update(float dt) {
        auto* scheduler = CCDirector::sharedDirector()->getScheduler();

        if (!m_fields->m_hasBaseScale) {
            float currentScale = scheduler->getTimeScale();
            m_fields->m_baseTimeScale = (currentScale > 0.001f) ? currentScale : 1.0f;
            m_fields->m_hasBaseScale = true;
        }

        float multiplier = resolveSpeedMultiplier();
        scheduler->setTimeScale(m_fields->m_baseTimeScale * multiplier);

        PlayLayer::update(dt);
    }

    void onQuit() {
        auto* scheduler = CCDirector::sharedDirector()->getScheduler();
        scheduler->setTimeScale(
            m_fields->m_hasBaseScale ? m_fields->m_baseTimeScale : 1.0f
        );
        PlayLayer::onQuit();
    }
};
