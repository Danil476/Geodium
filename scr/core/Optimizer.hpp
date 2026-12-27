#pragma once

namespace geodium {

    // Purges unused textures (with a cooldown).
    void safeCleanupTextures(const char* reason);

    // Delayed cleanup flag after leaving a level.
    void requestCleanup();
    bool consumePendingCleanup();

    // Asynchronous preloading of common level textures.
    void preloadCommonLevelTextures();

    // Cache diagnostics (debug builds only).
    void logCacheStats(const char* tag);

} // namespace geodium
