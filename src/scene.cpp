#include "scene.h"
#include "assimp/Importer.hpp"
#include "assimp/scene.h"
#include <assimp/postprocess.h> 
#include "object3d.h"
#include <iostream>
#include <memory>
#include <vector>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glbinding/gl/gl.h>
#include <glbinding/Binding.h>

Scene::Scene(){

}

void Scene::importGltfScene(const std::string path) {
    Assimp::Importer importer;

    const aiScene* scene = importer.ReadFile(path,
    aiProcess_Triangulate |    // convert all polygons to triangles
    aiProcess_JoinIdenticalVertices |  // merge duplicates
    aiProcess_ImproveCacheLocality
    );

    if (!scene || !scene->mRootNode || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE)) {
        std::cerr << "Error loading model: " << importer.GetErrorString() << std::endl;
    }

    
    for (unsigned int i = 0; i < scene->mNumMeshes; ++i) {
        aiMesh* mesh = scene->mMeshes[i];
        std::vector<float> vertices;
        std::vector<GLuint> indices;
        std::string name = mesh->mName.C_Str();

        for (unsigned int j = 0; j < mesh->mNumVertices; ++j) {
        aiVector3D pos = mesh->mVertices[j];
        aiVector3D normal = mesh->HasNormals() ? mesh->mNormals[j] : aiVector3D(0, 0, 0);

        // positions
        vertices.push_back(pos.x);
        vertices.push_back(pos.y);
        vertices.push_back(pos.z);

        // normals
        vertices.push_back(normal.x);
        vertices.push_back(normal.y);
        vertices.push_back(normal.z);
        }

        // --- 2. Extract indices ---
        for (unsigned int k = 0; k < mesh->mNumFaces; ++k) {
            aiFace face = mesh->mFaces[k];
            for (unsigned int ki = 0; ki < face.mNumIndices; ++ki) {
                indices.push_back(face.mIndices[ki]);
            }
        }
        
        auto obj = std::make_unique<Object3D>(vertices, indices, name);

        addObject(std::move(obj));
        
        std::cout << "Loaded " << vertices.size() / 6 << " vertices and " 
                << indices.size() / 3 << " triangles." << std::endl;
    }

}

void Scene::addCamera(std::unique_ptr<Camera> cam) {
    camera = std::move(cam);  // replaces any existing camera
}

void Scene::addLight(std::unique_ptr<Light> l) {
    light = std::move(l);
}
void Scene::addObject(std::unique_ptr<Object3D> object) {
    objects.push_back(std::move(object));
}

void Scene::reloadAllShaders() {
    for (const auto& obj : objects) {
        obj->loadShaders();
        obj->initLocation(*camera);
        glUseProgram(obj->shaderProgram);
        light->createUniform(*obj);
        obj->draw();
    }
}

void Scene::drawAllObjects() {
    
    float time = glfwGetTime();
   
    for (const auto& obj : objects) {
        light->update(time);
        
        glm::mat4 model = glm::rotate(
            glm::mat4(1.0f),
            (float)time,
            glm::vec3(0.0f,1.0f,0.0f));
        obj->updateLocation(model);
        glUseProgram(obj->shaderProgram);  // bind shader first
        glUniformMatrix4fv(obj->viewLoc, 1, GL_FALSE, glm::value_ptr(camera->view));
        glUniformMatrix4fv(obj->projLoc, 1, GL_FALSE, glm::value_ptr(camera->projection));

        obj->draw(); 
    }
}