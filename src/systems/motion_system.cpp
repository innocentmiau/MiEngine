#include "motion_system.h"

void MotionSystem::update(
    std::unordered_map<unsigned int,TransformComponent> &transformComponents,
    std::unordered_map<unsigned int,PhysicsComponent> &physicsComponents,
    float deltaTime) {

    for (auto& [entity, physics] : physicsComponents) {
        transformComponents[entity].position += physics.velocity * deltaTime;
        transformComponents[entity].eulers += physics.eulerVelocity * deltaTime;
        if (transformComponents[entity].eulers.z > 360) {
            transformComponents[entity].eulers.z -= 360;
        }
    }
}