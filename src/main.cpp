#include "Renderer.h"
#include <GLFW/glfw3.h>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace yard;

namespace {
State state;
struct Camera {
    float angle = .45f, height = .15f, radius = 13.f;
    V position() const {
        V target(0, 1.9f, 1.5f);
        float r = radius * cosf(height);
        return target + V(r * sinf(angle), radius * sinf(height), r * cosf(angle));
    }
    void move(GLFWwindow *w, float dt) {
        auto key = [&](int k) { return glfwGetKey(w, k) == GLFW_PRESS ? 1.f : 0.f; };
        angle += (key(GLFW_KEY_RIGHT) - key(GLFW_KEY_LEFT)) * dt;
        height += (key(GLFW_KEY_UP) - key(GLFW_KEY_DOWN)) * dt * .7f;
        height = glm::clamp(height, .015f, 1.35f);
        radius += (key(GLFW_KEY_S) - key(GLFW_KEY_W)) * dt * 4;
        radius = glm::clamp(radius, 4.f, 24.f);
    }
} camera;

void keys(GLFWwindow *w, int key, int, int action, int) {
    if (action != GLFW_PRESS)
        return;
    switch (key) {
    case GLFW_KEY_E:
        state.openDoor = !state.openDoor;
        break;
    case GLFW_KEY_F:
        state.openGate = !state.openGate;
        break;
    case GLFW_KEY_N:
        state.night = !state.night;
        break;
    case GLFW_KEY_T:
        state.shadows = !state.shadows;
        break;
    case GLFW_KEY_P:
        state.paused = !state.paused;
        break;
    case GLFW_KEY_R:
        state = State();
        camera = Camera();
        break;
    case GLFW_KEY_ESCAPE:
        glfwSetWindowShouldClose(w, 1);
        break;
    }
}

void frame(Renderer &renderer, int w, int h) {
    V eye = camera.position();
    M view = glm::lookAt(eye, V(0, 1.9f, 1.5f), Y);
    M proj = glm::perspective(glm::radians(44.f), float(w) / h, .05f, 110.f);
    renderer.draw(w, h, proj, view, eye, state);
}

void run(GLFWwindow *window) {
    Renderer renderer;
    renderer.init();
    glfwSetKeyCallback(window, keys);
    double last = glfwGetTime();
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        int w, h;
        glfwGetFramebufferSize(window, &w, &h);
        if (w == 0 || h == 0) {
            glfwWaitEvents();
            continue;
        }
        double now = glfwGetTime();
        float dt = glm::min(.08f, float(now - last));
        last = now;
        camera.move(window, dt);
        state.tick(dt);
        frame(renderer, w, h);
        glfwSwapBuffers(window);
    }
}
} // namespace
int main() {
    try {
#ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        std::wstring exe(32768, L'\0');
        DWORD len = GetModuleFileNameW(nullptr, exe.data(), static_cast<DWORD>(exe.size()));
        if (!len || len >= exe.size())
            throw std::runtime_error("Cannot determine executable path");
        exe.resize(len);
        std::filesystem::current_path(std::filesystem::path(exe).parent_path());
#endif
        if (!glfwInit())
            throw std::runtime_error("GLFW initialization failed");
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_STENCIL_BITS, 8);
        glfwWindowHint(GLFW_SAMPLES, 4);
        GLFWwindow *window =
            glfwCreateWindow(1280, 720, u8"Деревенский домик | Макаренко А. В. | О746Б", nullptr, nullptr);
        if (!window)
            throw std::runtime_error("OpenGL 4.0 required. Check your graphics driver.");
        glfwMakeContextCurrent(window);
        glewExperimental = GL_TRUE;
        if (glewInit() != GLEW_OK)
            throw std::runtime_error("GLEW initialization failed");
        glfwSwapInterval(1);
        std::cout << u8"Стрелки — обзор, W/S — расстояние, E — дверь, F — калитка\n"
                     u8"N — день или вечер, T — дневные тени, P — пауза, R — сброс, Esc — выход\n";
        run(window);
        glfwDestroyWindow(window);
        glfwTerminate();
        return 0;
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
#ifdef _WIN32
        MessageBoxA(nullptr, e.what(), "VillageHouse", MB_OK | MB_ICONERROR);
#endif
        glfwTerminate();
        return 1;
    }
}
