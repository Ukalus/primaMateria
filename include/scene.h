#ifndef SCENE_H
#define SCENE_H

#include <glbinding/gl/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
#include <vector>
#include "camera.h"
#include "light.h"
#include "entity.h"
using namespace gl;

class Scene {
public:
    Scene();
    std::unique_ptr<Camera> camera;                 
    std::unique_ptr<Light> light;    
    std::vector<std::shared_ptr<Entity>> entities;
    void reloadAllShaders();
    void importGltfScene(std::string path);
    void drawAllObjects();
    void addCamera(std::unique_ptr<Camera> camera);
    void addLight(std::unique_ptr<Light> light);
    void addEntity(std::shared_ptr<Entity> n_entity);
    std::weak_ptr<Entity> activeEntity;
};

#endif

