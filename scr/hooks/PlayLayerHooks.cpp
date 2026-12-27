#include "core/Optimizer.hpp"

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(GeodiumPlayLayer, PlayLayer) {
    // GD 2.2: init takes (GJGameLevel*, bool dontCreateObjects) - no useReplay
    bool init(GJGameLevel * level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        return true;
    }

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        geodium::logCacheStats("PlayLayer::setupHasCompleted");
    }

    void onQuit() {
        geodium::requestCleanup();
        PlayLayer::onQuit();
    }
};
