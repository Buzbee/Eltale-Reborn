#ifndef __ZELDA_STEREO_H__
#define __ZELDA_STEREO_H__

#include <cstdint>
#include <filesystem>

#include "common/rt64_user_configuration.h"

// Stereoscopic 3D settings (src/game/stereo.cpp). The rendering is RT64's (runtime-patches/rt64-1-stereoscopic-3d.patch): it
// draws each frame twice, once per eye, and packs the pair for the display. The game tells it nothing: every perspective
// projection is the world, every orthographic one the HUD, the menus and the transitions, which sit on the screen plane or
// at the HUD Depth. With the mode Off, everything here is inert: the game is drawn once, as without it.
namespace zelda64::stereo {
    // The modes, in the order of RT64::UserConfiguration::StereoMode's values the menu offers. The name is what the menu shows.
    struct ModeInfo {
        RT64::UserConfiguration::StereoMode mode;
        const char *id;     // in stereo.json
        const char *label;  // on the menu
    };
    const ModeInfo *modes(uint32_t *count);

    // The options with their ranges. The values are the ones the menu shows: HUD Depth -100..100 %, convergence in tenths
    // (1..500 = 0.1..50), gamma in hundredths (100..200).
    struct Options {
        uint32_t mode = 0;               // an index into modes()
        int32_t separation = 10;         // 0..50
        int32_t convergence = 100;       // 1..500, tenths
        int32_t hud_depth = 0;           // -100..100
        bool auto_convergence = false;
        int32_t comfort_target = 0;      // -20..30
        int32_t ghost_contrast = 100;    // 50..100
        int32_t ghost_black_floor = 0;   // 0..20
        int32_t gamma = 100;             // 100..200, hundredths

        bool operator==(const Options &) const = default;
        void clamp();
    };

    // The settings in force. Safe to call from any thread.
    Options current();
    // What the menu edits, before Apply. Main thread (the menu) only.
    Options &pending();
    // Whether the menu's values differ from the ones in force.
    bool changed();
    // Puts the menu's values in force: sends them to the renderer and saves them.
    void apply();
    // The menu's values back to the ones in force.
    void revert();
    // The menu's values to their defaults (not in force until applied).
    void reset_pending();

    // The file next to the other settings: loads it into force and the menu (the defaults when it isn't there), saves it.
    void load(const std::filesystem::path &path);
    void save(const std::filesystem::path &path);
}

#endif
