//
// Created by edik on 11/6/22.
//

#include <iostream>
#include "Curve.h"

Curve::Curve() {
    std::cout << "Curve created" << std::endl;
}

void Curve::add(float term, float value) {
    terms.push_back(term);
    values.push_back(value);
}

std::string Curve::to_string() {
    return "<pricing.Curve size '" + std::to_string(terms.size()) + "'>";
}

const std::vector<float> &Curve::getTerms() const {
    return terms;
}
