//
// Created by edik on 11/6/22.
//

#include <iostream>
#include "Curve.h"

Curve::Curve(unsigned int size):values(size) 
{
    //std::cout << "Curve created" << std::endl;
}


std::string Curve::to_string() {
    return "<pricing.Curve size '" + std::to_string(values.size()) + "'>";
}

