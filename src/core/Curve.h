#pragma once

#include <string>
#include <vector>

class Curve {
public:
    Curve();
    void add(float term, float value);
    std::string to_string();

    const std::vector<float> &getTerms() const;

    std::vector<float> terms;
private:
    std::vector<float> values;

};
