#include "engine/Entity.hpp"

// Entity is mostly data + inline accessors; TU kept for future
// component registration / serialization code.
namespace engine {
namespace detail {
int entity_tu_anchor() { return 0; }
} // namespace detail
} // namespace engine
