#ifndef __ZELDA_SAVE_STATES_H__
#define __ZELDA_SAVE_STATES_H__

namespace zelda64::save_states {
    // Registers the runtime's safe point callback (the states are taken and loaded at its moments).
    void init();

    // Reads the bindings (F5 save, F7 load, F6 next slot, and their controller combos), once a frame from the main thread (update_gfx).
    void poll();

    // The next slot, 1 to 9 and round.
    void next_slot();

    // Waits (a few seconds at most) for the states being written, at exit.
    void wait_for_writes();
}

#endif
