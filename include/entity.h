// a entity that all the other components, like object3D can be attached to
// it should be extendable,

#include "object3d.h"
#include "transform.h"
#include <memory>
#include <vector>
class Entity{
    public:
        std::string name;
        std::unique_ptr<Transform> transform;
        std::unique_ptr<Object3D> object3D;
        std::vector<std::unique_ptr<Entity>> entities;

        Entity(std::string n_name, std::unique_ptr<Transform> n_transform, std::unique_ptr<Object3D> n_object3D);
        
        void addEntity(std::unique_ptr<Entity> n_entity);
        void changeName(std::string n_name);
        void replaceTransform(std::unique_ptr<Transform> n_transform);
        void replaceObject3D(std::unique_ptr<Object3D> n_object3D);
};