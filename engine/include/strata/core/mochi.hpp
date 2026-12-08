#pragma once
// Mochirata (mochi5z/Mochirata, a fork of Strata for one PC): the switches of its changes.  Every change is off unless its
// environment variable is set, so the default path is the official one.
#include <cstdlib>

namespace strata::mochi {

/// An environment switch: set and not "0" (read once per call site's first use).
inline bool env_on(const char* name) {
    const char* v = std::getenv(name);
    return v != nullptr && v[0] != '\0' && !(v[0] == '0' && v[1] == '\0');
}

/// M1 (MOCHI_RESIDENT_VRAM=1): in the resident RAM mode (the RAM copy holds the experts the GPU cache does not) the server's
/// VRAM command is accepted.  An expert whose slot a shrink takes back is then in neither the GPU cache nor the RAM copy and
/// is read from the model files (the file tier) until a grow refills the slot; the answers are the same, the decode is slower
/// while the cache is small.  The picture reader's room is then made on demand, as in the arena, instead of being kept in
/// the reserve from the start.
inline bool resident_vram() {
    static const bool on = env_on("MOCHI_RESIDENT_VRAM");
    return on;
}

}  // namespace strata::mochi
