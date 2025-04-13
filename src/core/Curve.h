#pragma once

#include <string>
#include <vector>

class Curve {
    public:
        explicit Curve(unsigned int size);
        std::string to_string();

    private:
        std::vector<double> values;
};
