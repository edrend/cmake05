#pragma once

#include <string>
#include <vector>
#include <functional>

class Curve {
    public:
        explicit Curve(unsigned int size);
        std::string to_string();

        bool operator==(const Curve& other) const {
            return values == other.values;
        }

        bool operator!=(const Curve& other) const {
            return !(*this == other);
        }

        const std::vector<double>& get_values() const { return values; }

    private:
        std::vector<double> values;
};

namespace std {
    template <>
    struct hash<Curve> {
        size_t operator()(const Curve& c) const {
            size_t h = 0;
            for (double v : c.get_values()) {
                h ^= hash<double>{}(v) + 0x9e3779b9 + (h << 6) + (h >> 2);
            }
            return h;
        }
    };
}
