#ifndef __ZELDA_NOTICES_H__
#define __ZELDA_NOTICES_H__

#include <string>

namespace zelda64::notices {
    // A line in the top left corner for a few seconds, from any thread; with replace, it takes the place of the
    // one shown instead of waiting its turn.
    void show(const std::string& text, bool replace = false);

    // As show, whatever Save State Notifications is set to: one saying something couldn't be done.
    void show_failure(const std::string& text);

    // Shows and clears the lines, once a frame from the main thread (update_gfx).
    void update();
}

#endif
