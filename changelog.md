# Changelog

## <cg>v1.0.1Alpha</c> (2026-12-20)
* <cg>Removed</c> `removeUnusedSpriteFrames()` — this eliminates the risk of breaking the UI or GD icons.
* Texture <cg>cleanup</c> has been moved to `onEnter` (via `scheduleOnce`) to avoid conflicts with scene transitions and rendering.
* <cg>Cleanup</c> no longer occurs within `PlayLayer::init`, ensuring that level loading is not slowed down by synchronous `glDeleteTextures` calls.
* A global `CCObject` is now <cg>used</c> for the `addImageAsync` callback, preventing "use-after-free" errors in cases where a player exits the level screen quickly.
* <cg>Replaced</c> the "fake" `async::spawn` with `CCTextureCache::addImageAsync` — the standard, cross-platform mechanism provided by Cocos2d-x.

## <cg>v1.0.0Alpha (not public yet)</c> (2026-12-16)
Inital release