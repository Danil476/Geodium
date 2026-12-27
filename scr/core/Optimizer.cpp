#include "Optimizer.hpp"
#include <Geode/Geode.hpp>

#include <chrono>
#include <vector>
#include <string>

using namespace geode::prelude;

namespace geodium {

    namespace {

        bool g_pendingCleanup = false;
        std::chrono::steady_clock::time_point g_lastCleanup{};

        class GlobalPreloadNotifier : public cocos2d::CCObject {
        public:
            void onTextureLoaded(cocos2d::CCObject*) {
                // Texture is already stored in CCTextureCache.
            }
        };

        GlobalPreloadNotifier* getPreloadNotifier() {
            static GlobalPreloadNotifier* notifier = [] {
                auto* n = new GlobalPreloadNotifier();
                n->retain();
                return n;
                }();
            return notifier;
        }

    } // anonymous namespace

    void safeCleanupTextures(const char* reason) {
        auto now = std::chrono::steady_clock::now();

#ifdef GEODE_IS_MOBILE
        constexpr auto cooldown = std::chrono::seconds(5);
#else
        constexpr auto cooldown = std::chrono::seconds(8);
#endif

        if (g_lastCleanup.time_since_epoch().count() != 0 &&
            now - g_lastCleanup < cooldown) {
            return;
        }
        g_lastCleanup = now;

        auto* cache = cocos2d::CCTextureCache::sharedTextureCache();
        if (!cache) return;

        cache->removeUnusedTextures();
        log::info("Geodium: unused textures purged ({})", reason);
    }

    void requestCleanup() {
        g_pendingCleanup = true;
    }

    bool consumePendingCleanup() {
        bool was = g_pendingCleanup;
        g_pendingCleanup = false;
        return was;
    }

    void preloadCommonLevelTextures() {
        auto* cache = cocos2d::CCTextureCache::sharedTextureCache();
        auto* fileUtils = cocos2d::CCFileUtils::sharedFileUtils();
        if (!cache || !fileUtils) return;

        static const std::vector<std::string> candidates = {
            "game_bg_01_001.png",
            "ground_01_001.png"
        };

        for (const auto& name : candidates) {
            if (cache->textureForKey(name.c_str()) != nullptr) continue;

            // GD 2.2: second arg = skipSuffix. false -> resolve -hd / -uhd / -ipadhd
            std::string fullPath = fileUtils->fullPathForFilename(name.c_str(), false);
            if (fullPath.empty() || !fileUtils->isFileExist(fullPath)) continue;

            // GD 2.2: addImageAsync now takes 5 args
            cache->addImageAsync(
                name.c_str(),
                getPreloadNotifier(),
                menu_selector(GlobalPreloadNotifier::onTextureLoaded),
                0,
                cocos2d::kCCTexture2DPixelFormat_Default
            );
        }
    }

    void logCacheStats(const char* tag) {
#ifdef GEODE_DEBUG
        auto* cache = cocos2d::CCTextureCache::sharedTextureCache();
        if (!cache) return;
        log::debug("Geodium cache stats [{}]:", tag);
        cache->dumpCachedTextureInfo();
#else
        (void)tag;
#endif
    }

} // namespace geodium
