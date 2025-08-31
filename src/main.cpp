// main.cpp
#include "scene.h"
#include <iostream>
#include <memory>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glbinding/gl/gl.h>
#include <glbinding/Binding.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "camera.h"
#include "light.h"

// Dear ImGui
#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

using namespace gl; // glbinding namespace

// ----------------- Main -----------------
int main() {
    if (!glfwInit()) { std::cerr << "Failed to init GLFW\n"; return -1; }

    GLFWwindow* window = glfwCreateWindow(800, 600, "Rotating Cube", nullptr, nullptr);
    if (!window) { std::cerr << "Failed to create window\n"; glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);

    // Initialize glbinding with the OpenGL function loader from GLFW
    glbinding::Binding::initialize(glfwGetProcAddress);

    // --- Changed to glbinding style ---
    gl::glEnable(gl::GL_DEPTH_TEST);
    gl::glClearColor(0.1f, 0.2f, 0.3f, 1.0f);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    ImGui::StyleColorsDark();

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330"); // GLSL version

    Scene scene;
    scene.importGltfScene("../models/water.glb");
    scene.addCamera(std::make_unique<Camera>());
    scene.addLight(std::make_unique<Light>());
    scene.reloadAllShaders();

    float lastTime = glfwGetTime();
    while (!glfwWindowShouldClose(window)) {
        float currentTime = glfwGetTime();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        scene.camera->processInput(window, deltaTime);

        // --- Changed to glbinding style ---
        gl::glClear(gl::GL_COLOR_BUFFER_BIT | gl::GL_DEPTH_BUFFER_BIT);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // --- Example Hello World Window ---
        ImGui::Begin("Scene Graph:");
        ImGui::Text("Welcome to ukalus3D!");
        ImGui::Text("Number of objects: %zu", scene.entities.size());
        ImGui::BeginChild("ItemListScroll", ImVec2(0, 200), true);

        for (size_t i = 0; i < scene.entities.size(); i++) {
    auto& entity = scene.entities[i]; // shared_ptr<Entity>&

    if (ImGui::Selectable(entity->name.c_str())) {
        std::cout << "Clicked on " << entity->name << std::endl;

        scene.activeEntity = entity; 

        if (auto e = scene.activeEntity.lock()) {
            std::cout << "Active Entity is now: " << e->name << std::endl;
        }
    }
}


        ImGui::EndChild();
        if (ImGui::Button("move camera up")) {
            scene.camera->updatePosition(0, 1, 0);
        }
        if (ImGui::Button("Create Object")) {
            scene.importGltfScene("../models/monkey.glb");
            scene.reloadAllShaders();
        }

        if (ImGui::Button("Quit")) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }
        ImGui::End();

        if (auto e = scene.activeEntity.lock()) {
            ImGui::Begin("Entity overview");
            ImGui::Text("Name: %s",e->name.c_str());
            ImGui::Text("Transform:");
            ImGui::InputFloat3("Position:", &e->transform->position[0]);
            ImGui::InputFloat3("Rotation:", &e->transform->rotation[0]);
            ImGui::InputFloat3("Scale:", &e->transform->scale[0]);

            ImGui::End();
        }

        // Rendering
        ImGui::Render();
        scene.drawAllObjects();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();

        
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
