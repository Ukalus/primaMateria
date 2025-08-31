
#include "entity.h"
#include "object3d.h"
#include <vector>

// A entity is a Collection of different elements in the scene
// if you add a Transform it can be interacted with in the 3DEditor
// you can collect other entities under a entity;


Entity::Entity(std::string n_name, std::unique_ptr<Transform> n_transform, std::unique_ptr<Object3D> n_object3D) {
    name = n_name;
    transform = std::move(n_transform);
    object3D = std::move(n_object3D);
    std::vector<Entity> entities;
}


void Entity::addEntity(std::unique_ptr<Entity> n_entity){
    entities.push_back(std::move(n_entity));
}

void Entity::changeName(std::string n_name) {
    name = std::move(n_name);
}

void Entity::replaceTransform(std::unique_ptr<Transform> n_transform){
    transform = std::move(n_transform);
}
void Entity::replaceObject3D(std::unique_ptr<Object3D> n_object3D){
    object3D = std::move(n_object3D);
}