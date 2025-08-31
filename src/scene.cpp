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
        auto transform = std::make_unique<Transform>();
        auto entity = std::make_shared<Entity>(
            name,
            std::move(transform),
            std::move(obj)
        );
        addEntity(std::move(entity));
        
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
void Scene::addEntity(std::shared_ptr<Entity> n_entity) {
 entities.push_back(n_entity);
}

void Scene::reloadAllShaders() {
    for (const auto& ent : entities) {
        ent->object3D->loadShaders();
        ent->object3D->initLocation(*camera);
        glUseProgram(ent->object3D->shaderProgram);
        light->createUniform(*ent->object3D);
        ent->object3D->draw();
    }
}

void Scene::drawAllObjects() {
    
    float time = glfwGetTime();
   
    for (const auto& ent : entities) {
        light->update(time);
        
        glm::mat4 model = glm::rotate(
            glm::mat4(1.0f),
            (float)time,
            glm::vec3(0.0f,1.0f,0.0f));
        ent->object3D->updateLocation(model);
        glUseProgram(ent->object3D->shaderProgram);  // bind shader first
        glUniformMatrix4fv(ent->object3D->viewLoc, 1, GL_FALSE, glm::value_ptr(camera->view));
        glUniformMatrix4fv(ent->object3D->projLoc, 1, GL_FALSE, glm::value_ptr(camera->projection));

        ent->object3D->draw(); 
    }
}