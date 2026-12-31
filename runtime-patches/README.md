# Changes to rt64, plume and the runtime

`apply.cmake` applies these to `lib/rt64`, to plume (rt64's own submodule) and to `lib/N64ModernRuntime` when CMake configures, in order of name. Doing
it again changes nothing.

- `rt64-1-stereoscopic-3d.patch`: stereoscopic 3D, from Rayman 2: Recompiled's (its `rt64-4` to `rt64-11`), made over this
  project's rt64: a second pass per frame for the other eye, the per-eye projections (a perspective projection is the world,
  an orthographic one the HUD, the menus and the transitions), the compose shader that packs the pair into the display's
  layout, the depth sampler behind Auto Convergence and the Leia SR weaver (loaded at run time from `eltale_leia_sr.dll`, if
  it is there). The options are `src/game/stereo.cpp`'s.
- `plume-1-image-to-buffer-readback.patch`: image to buffer copies on Vulkan, which the depth sampler reads the depth with
  (Direct3D 12 does it already).
- `N64ModernRuntime-1-save-states.patch`: save states, from Rayman 2: Recompiled's (its `N64ModernRuntime-2` and `-3`), made
  over this project's older runtime: a state taken and loaded at a safe point (every game thread but the running one
  waiting), the threads', message queues' and timers' state, the VI and the RSP's, and the memory the patches keep. The keys,
  files and options are `src/game/save_states.cpp`'s.
- `rt64-2-raytracing-constants-inline.patch`: the ray tracer's two array size constants (`MaxDenoisePasses`, `DiagDecalSlots`) are
  `static constexpr`, so a Debug build that takes one by reference (`std::min`) links.
- `rt64-3-rice-hash-live-matching.patch`: GLideN64 texture packs, from Rayman 2: Recompiled's (its `rt64-7`): RT64 works out each
  texture's Rice hash (CRC, N64 format and size, palette CRC) as the game loads it from TMEM and uses the Rice-named PNG of a
  texture pack for it, so a converted pack needs no dumped database. The conversion is `src/game/gliden64_packs.cpp`'s.
