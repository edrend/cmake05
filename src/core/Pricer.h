#include "Instrument.h"
#include <expected>
#include <string>
namespace pricer {

class Pricer {
    public
        std::expected<double, std::string>
        price(const instrument::instrument_variant &instrument);
};
} // namespace pricer
