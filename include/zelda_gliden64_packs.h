#ifndef __ZELDA_GLIDEN64_PACKS_H__
#define __ZELDA_GLIDEN64_PACKS_H__

#include <filesystem>
#include <string>

namespace zelda64::texture_packs {
    // src/game/gliden64_packs.cpp: asks (prompts) about each GLideN64 texture pack (.htc or .hts) in the mods folder not
    // converted yet, then converts the ones the player agrees to (RT64 finds a texture by its Rice name, so a converted
    // pack needs nothing dumped). Called when the launcher first shows and by the Mods menu's refresh, which follows an install.
    void unpack_gliden64_packs();
    // On the main thread (update_gfx): shows the prompts and the conversion's progress, and once a pack is done has the
    // runtime open it.
    void update_unpacking();
    // The mod id of the pack a .htc unpacks into.
    std::string gliden64_pack_id(const std::filesystem::path& htc);
    // Whether a file is a GLideN64 texture pack (.htc or .hts): the Mods menu's installer copies it into the mods folder as
    // it is.
    bool is_gliden64_pack(const std::filesystem::path& file);
}

#endif
