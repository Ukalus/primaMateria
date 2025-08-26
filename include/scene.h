#ifndef SCENE_H
#define SCENE_H

#include <glbinding/gl/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
#include <vector>
#include "camera.h"
#include "object3d.h"
#include "light.h"

using namespace gl;

class Scene {
public:
    Scene();
    std::unique_ptr<Camera> camera;                 
    std::unique_ptr<Light> light;    
    std::vector<std::unique_ptr<Object3D>> objects; 
    void reloadAllShaders();
    void importGltfScene(std::string path);
    void drawAllObjects();
    void addCamera(std::unique_ptr<Camera> camera);
    void addLight(std::unique_ptr<Light> light);
    void addObject(std::unique_ptr<Object3D> object);
};

#endif

