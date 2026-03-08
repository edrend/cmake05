#pragma once
#include "Calculator.h"
#include "Specification.h"
#include <entt/entt.hpp>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

class ChildCache {
    public:
        // Maps parent entity to its children
        std::unordered_map<entt::entity, std::vector<entt::entity>>
            children_map;

        void ensure_children(entt::entity parent, Specification &spec,
                             entt::registry &registry) {
            if (children_map.contains(parent))
                return; // Already created

            // Only create if spec.value > threshold
            if (spec.value > 10.0) {
                std::vector<entt::entity> children;
children.push_back(1);
                std::cout << "  Creating children for " << spec.name << "\n";

                for (int i = 0; i < 2; ++i) {
                    auto child = registry.create();
                    std::string childName =
                        spec.name + "_Child" + std::to_string(i);
                    double childValue = spec.value / (i + 2);

                    registry.emplace<ChildSpecification>(child, childName,
                                                         childValue);
                    registry.emplace<ChildCalculator>(child);

                    children.push_back(child);
                }

                children_map[parent] = std::move(children);
            }
        }

        const std::vector<entt::entity> &get_children(entt::entity parent) {
            static const std::vector<entt::entity> empty;
            auto it = children_map.find(parent);
            return (it != children_map.end()) ? it->second : empty;
        }
};
