#include "core/Optimizer.hpp"

#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class $modify(GeodiumMenuLayer, MenuLayer) {
    void onEnter() {
        MenuLayer::onEnter();

        // Delay cleanup so scene transition animation finishes first.
        float delay = geodium::consumePendingCleanup() ? 0.75f : 1.5f;
        this->scheduleOnce(schedule_selector(GeodiumMenuLayer::delayedCleanup), delay);
    }

    void delayedCleanup(float) {
        geodium::safeCleanupTextures("MenuLayer");
    }
};

class $modify(GeodiumLevelSelectLayer, LevelSelectLayer) {
    void onEnter() {
        LevelSelectLayer::onEnter();

        if (geodium::consumePendingCleanup()) {
            this->scheduleOnce(schedule_selector(GeodiumLevelSelectLayer::delayedCleanup), 0.75f);
        }
    }

    void delayedCleanup(float) {
        geodium::safeCleanupTextures("LevelSelectLayer");
    }
};

class $modify(GeodiumLevelInfoLayer, LevelInfoLayer) {
    void onEnter() {
        LevelInfoLayer::onEnter();
        // Start preloading while the player is viewing level info.
        geodium::preloadCommonLevelTextures();
    }

    void onPlay(cocos2d::CCObject * sender) {
        // Fallback if textures were not preloaded in onEnter.
        geodium::preloadCommonLevelTextures();
        LevelInfoLayer::onPlay(sender);
    }
};
