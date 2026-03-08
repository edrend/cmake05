#pragma once
#include <entt/entt.hpp>
struct Specification {
        Specification(std::string name_, double value_)
            : name(std::move(name_)),
              value(value_) {};
        Specification()
            : name{"PV"},
              value{0} {};

        std::string name;
        double value;
        entt::entity child = entt::null;
};
struct ChildSpecification {
        std::string name;
        double value;
};
