// Stereoscopic 3D settings: the options of Rayman 2: Recompiled's (Super Mario 64: Recompiled's, without its menu scenes),
// kept apart from graphics.json because the menu's graphics config belongs to the runtime. They are saved in stereo.json
// next to the other settings, shown on the graphics tab (assets/config_menu/graphics.rml, src/ui/ui_config.cpp) and sent to
// RT64 (zelda64::renderer::set_stereo_config). The rendering is runtime-patches/rt64-1-stereoscopic-3d.patch.
#include "zelda_stereo.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <mutex>

#include "json/json.hpp"

#include "zelda_config.h"
#include "zelda_render.h"

namespace {
    using StereoMode = RT64::UserConfiguration::StereoMode;
    using zelda64::stereo::ModeInfo;
    using zelda64::stereo::Options;

    const ModeInfo mode_table[] = {
        {StereoMode::Off, "Off", "Off"},
        {StereoMode::SideBySide, "SideBySide", "SbS"},
        {StereoMode::SideBySideFull, "SideBySideFull", "SbS (Full)"},
        {StereoMode::TopAndBottom, "TopAndBottom", "TaB"},
        {StereoMode::RowInterlaced, "RowInterlaced", "RowInt"},
        {StereoMode::RowInterlacedReversed, "RowInterlacedReversed", "RowInt Rev."},
        {StereoMode::ColumnInterlaced, "ColumnInterlaced", "ColInt"},
        {StereoMode::Checkerboard, "Checkerboard", "Checker"},
        {StereoMode::Anaglyph, "Anaglyph", "Anaglyph"},
        {StereoMode::CrossEye, "CrossEye", "Cross-eye"},
#ifdef _WIN32
        {StereoMode::LeiaSR, "LeiaSR", "Leia SR"},
#endif
    };
    constexpr uint32_t mode_count = sizeof(mode_table) / sizeof(mode_table[0]);

    std::mutex state_mutex;
    Options in_force;   // under state_mutex
    Options editing;    // the menu's thread

    // HUD Depth is -100..100 % on the menu, and RT64's slider runs 0..100 with 50 on the screen plane.
    uint32_t hud_depth_slider(int32_t percent) {
        return static_cast<uint32_t>(50 + std::lround(std::clamp(percent, -100, 100) / 2.0));
    }

    void send(const Options &o) {
        const uint32_t mode_index = std::min(o.mode, mode_count - 1);
        // The comfort target is signed and travels biased by +50.
        const uint32_t comfort_biased = static_cast<uint32_t>(std::clamp(o.comfort_target, -50, 60) + 50);
        zelda64::renderer::set_stereo_config(mode_table[mode_index].mode, static_cast<uint32_t>(o.separation),
            static_cast<uint32_t>(o.convergence), hud_depth_slider(o.hud_depth), o.auto_convergence, comfort_biased,
            static_cast<uint32_t>(o.ghost_contrast), static_cast<uint32_t>(o.ghost_black_floor), static_cast<uint32_t>(o.gamma));
    }

    template <typename T>
    void read_key(const nlohmann::json &j, const char *key, T &out) {
        auto it = j.find(key);
        if (it != j.end() && !it->is_null()) {
            try {
                out = it->get<T>();
            } catch (const nlohmann::json::exception &) {
            }
        }
    }
}

const ModeInfo *zelda64::stereo::modes(uint32_t *count) {
    *count = mode_count;
    return mode_table;
}

void zelda64::stereo::Options::clamp() {
    mode = std::min(mode, mode_count - 1);
    separation = std::clamp(separation, 0, 50);
    convergence = std::clamp(convergence, 1, 500);
    hud_depth = std::clamp(hud_depth, -100, 100);
    comfort_target = std::clamp(comfort_target, -20, 30);
    ghost_contrast = std::clamp(ghost_contrast, 50, 100);
    ghost_black_floor = std::clamp(ghost_black_floor, 0, 20);
    gamma = std::clamp(gamma, 100, 200);
}

zelda64::stereo::Options zelda64::stereo::current() {
    const std::lock_guard<std::mutex> lock(state_mutex);
    return in_force;
}

zelda64::stereo::Options &zelda64::stereo::pending() {
    return editing;
}

bool zelda64::stereo::changed() {
    return !(editing == current());
}

void zelda64::stereo::apply() {
    editing.clamp();
    {
        const std::lock_guard<std::mutex> lock(state_mutex);
        in_force = editing;
    }
    send(editing);
    save(zelda64::get_app_folder_path() / u8"stereo.json");
}

void zelda64::stereo::revert() {
    editing = current();
}

void zelda64::stereo::reset_pending() {
    editing = Options{};
}

void zelda64::stereo::load(const std::filesystem::path &path) {
    Options loaded;
    std::ifstream file(path);
    if (file.good()) {
        nlohmann::json j = nlohmann::json::parse(file, nullptr, false);
        if (j.is_object()) {
            std::string mode_id;
            read_key(j, "mode", mode_id);
            for (uint32_t i = 0; i < mode_count; i++) {
                if (mode_id == mode_table[i].id) {
                    loaded.mode = i;
                }
            }
            read_key(j, "separation", loaded.separation);
            read_key(j, "convergence", loaded.convergence);
            read_key(j, "hud_depth", loaded.hud_depth);
            read_key(j, "auto_convergence", loaded.auto_convergence);
            read_key(j, "comfort_target", loaded.comfort_target);
            read_key(j, "ghost_contrast", loaded.ghost_contrast);
            read_key(j, "ghost_black_floor", loaded.ghost_black_floor);
            read_key(j, "gamma", loaded.gamma);
        }
    }
    loaded.clamp();
    {
        const std::lock_guard<std::mutex> lock(state_mutex);
        in_force = loaded;
    }
    editing = loaded;
    send(loaded);
}

void zelda64::stereo::save(const std::filesystem::path &path) {
    if (path.empty()) {
        return;
    }
    const Options o = current();
    nlohmann::json j;
    j["mode"] = mode_table[std::min(o.mode, mode_count - 1)].id;
    j["separation"] = o.separation;
    j["convergence"] = o.convergence;
    j["hud_depth"] = o.hud_depth;
    j["auto_convergence"] = o.auto_convergence;
    j["comfort_target"] = o.comfort_target;
    j["ghost_contrast"] = o.ghost_contrast;
    j["ghost_black_floor"] = o.ghost_black_floor;
    j["gamma"] = o.gamma;
    std::ofstream file(path);
    file << std::setw(4) << j << std::endl;
}
