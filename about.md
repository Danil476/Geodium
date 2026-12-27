# Geodium

**Geodium** is a performance and memory optimization mod for Geometry Dash, designed to reduce Cocos2d-x memory overhead, eliminate cache misses, and speed up level loading.

## Features

* **Automatic Cache Cleanup** — Safely removes unused textures and sprite frames during transitions between the main menu and levels to prevent memory leaks and reduce RAM/VRAM usage.
* **Faster Level Loading** — Optimizes the level initialization pipeline by offloading heavy operations and minimizing main-thread stalls when starting a level.
* **Reduced Stuttering** — Helps keep texture and frame caches clean, reducing frame drops and cache misses during gameplay.

## How It Works

Geometry Dash relies on Cocos2d-x, which aggressively caches textures and sprite frames but often fails to release unused resources promptly. Over time, this leads to increased memory consumption, longer load times, and occasional stutters.

Geodium hooks into key game layers (`MenuLayer`, `PlayLayer`, and `LevelInfoLayer`) to:
1. Pre-parse and prepare level data as early as possible.
2. Flush unreferenced textures (`CCTextureCache::removeUnusedTextures`) and sprite frames (`CCSpriteFrameCache::removeUnusedSpriteFrames`) at safe checkpoints.
3. Minimize blocking work on the main thread during level startup.

## Notes & Compatibility

* Works automatically in the background; no in-game configuration required.
* Designed to be lightweight and safe for regular play.
* May overlap in function with other optimization mods; if you experience conflicts, try disabling similar mods.

## Feedback & Issues

If you encounter bugs, crashes, or compatibility issues, please report them with details about your Geometry Dash version and other installed mods. 
* *Report to Github Repo
* **Email:** [Contact the developer](mailto:awesome.danilgames@yandex.ru?subject=Geodium)