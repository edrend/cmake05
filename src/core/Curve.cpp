#include "Curve.h"
#include <iostream>

Curve::Curve(unsigned int size) : values(size) {
  // std::cout << "Curve created" << std::endl;
  auto x = 5;
  std::cout << x << std::endl;
}

std::string Curve::to_string() {
  return "<pricing.Curve size '" + std::to_string(values.size()) + "'>";
}
