#pragma once
#include "Specification.h"
struct ChildCalculator {
        double total = 0.0;

        void compute(const ChildSpecification &spec) {
            int intPart = static_cast<int>(spec.value);
            total = static_cast<double>(spec.name.length() + intPart);
        }
};
struct PVCalculator {
        double total = 0.0;

        void compute(const Specification &spec, entt::registry &registry) {
            int intPart = static_cast<int>(spec.value);
            total = static_cast<double>(spec.name.length() + intPart);

            // If a child is linked, also compute its contribution
            if (spec.child != entt::null && registry.valid(spec.child)) {
                if (registry.all_of<ChildSpecification, ChildCalculator>(
                        spec.child)) {
                    auto &childSpec =
                        registry.get<ChildSpecification>(spec.child);
                    auto &childCalc = registry.get<ChildCalculator>(spec.child);

                    childCalc.compute(childSpec);
                    total += childCalc.total; // Add child contribution
                }
            }
        }
};
