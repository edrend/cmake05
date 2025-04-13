#include <variant>

namespace instrument {

struct EquityStock {};
struct EquityOption {};
std::variant<EquityStock, EquityOption> instrument_variant;
} // namespace instrument
