#include "engine/Utils/Timer.hpp"

// Timer is header-only; this TU keeps the library non-empty for toolchains
// that dislike fully-empty static libs and gives us a place for future
// platform-specific clock code.
namespace engine {
namespace detail {
int timer_tu_anchor() { return 0; }
} // namespace detail
} // namespace engine
