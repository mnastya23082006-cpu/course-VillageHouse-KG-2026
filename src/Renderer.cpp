#include "Renderer.h"
#include <glm/gtc/type_ptr.hpp>
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <sstream>
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#include <stb_image.h>
namespace yard {
static GLuint compile(const std::string &path, GLenum type) {
    std::ifstream file("shaders/" + path);
    if (!file)
        throw std::runtime_error("Missing shaders/" + path);
    std::ostringstream stream;
    stream << file.rdbuf();
    std::string code = stream.str();
    const char *text = code.c_str();
    GLuint id = glCreateShader(type);
    glShaderSource(id, 1, &text, nullptr);
    glCompileShader(id);
    GLint ok = 0;
    glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[4096] = {};
        glGetShaderInfoLog(id, 4096, nullptr, log);
        throw std::runtime_error(path + " " + log);
    }
    return id;
}
static GLuint link(const char *vert, const char *frag) {
    GLuint a = compile(vert, GL_VERTEX_SHADER), b = compile(frag, GL_FRAGMENT_SHADER), id = glCreateProgram();
    glAttachShader(id, a);
    glAttachShader(id, b);
    glLinkProgram(id);
    glDeleteShader(a);
    glDeleteShader(b);
    GLint ok = 0;
    glGetProgramiv(id, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[4096] = {};
        glGetProgramInfoLog(id, 4096, nullptr, log);
        throw std::runtime_error(log);
    }
    return id;
}
static void set(GLuint p, const char *name, int i) {
    glUniform1i(glGetUniformLocation(p, name), i);
}
static void set(GLuint p, const char *name, V v) {
    glUniform3fv(glGetUniformLocation(p, name), 1, glm::value_ptr(v));
}
static void set(GLuint p, const char *name, const M &m) {
    glUniformMatrix4fv(glGetUniformLocation(p, name), 1, GL_FALSE, glm::value_ptr(m));
}
void GPUModel::upload(const Mesh &m) {
    count = GLsizei(m.indices.size());
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, m.vertices.size() * sizeof(Vertex), m.vertices.data(), GL_STATIC_DRAW);
    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(unsigned), m.indices.data(), GL_STATIC_DRAW);
    const size_t offsets[] = {offsetof(Vertex, pos), offsetof(Vertex, normal),  offsetof(Vertex, color),
                              offsetof(Vertex, uv),  offsetof(Vertex, surface), offsetof(Vertex, part)};
    const int dims[] = {3, 3, 3, 2, 1, 1};
    for (GLuint i = 0; i < 6; i++) {
        glEnableVertexAttribArray(i);
        glVertexAttribPointer(i, dims[i], GL_FLOAT, GL_FALSE, sizeof(Vertex),
                              reinterpret_cast<void *>(offsets[i]));
    }
}
void GPUModel::draw() const {
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_INT, nullptr);
}
GPUModel::~GPUModel() {
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
    glDeleteVertexArrays(1, &vao);
}
void Renderer::loadMaps() {
    const char *names[] = {"plain", "wood", "stone", "path", "grass"};
    glGenTextures(1, &maps);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D_ARRAY, maps);
    glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGB8, 512, 512, 5, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
    for (int layer = 0; layer < 5; layer++) {
        std::string path = std::string("textures/") + names[layer] + ".png";
        int w, h, n;
        auto data = stbi_load(path.c_str(), &w, &h, &n, 3);
        if (!data || w != 512 || h != 512) {
            stbi_image_free(data);
            throw std::runtime_error("Missing or invalid " + path);
        }
        glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, layer, w, h, 1, GL_RGB, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
    }
    glGenerateMipmap(GL_TEXTURE_2D_ARRAY);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}
void Renderer::init() {
    scene = link("scene.vert", "scene.frag");
    Scene world;
    world.build();
    opaque.upload(world.opaque);
    glass.upload(world.glass);
    ground.upload(world.ground);
    loadMaps();
    glEnable(GL_DEPTH_TEST);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}
void Renderer::draw(int w, int h, const M &projection, const M &view, V eye, const State &s) {
    glViewport(0, 0, w, h);
    if (s.night)
        glClearColor(.12f, .16f, .31f, 1);
    else
        glClearColor(.68f, .85f, .97f, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    glUseProgram(scene);
    set(scene, "vp", projection * view);
    set(scene, "door", pivot(doorHinge, s.door * pi / 2));
    set(scene, "gate", pivot(gateHinge, s.gate * pi / 2));
    set(scene, "eye", eye);
    set(scene, "lamp", lamp);
    set(scene, "night", int(s.night));
    set(scene, "maps", 0);
    set(scene, "shadow", 0);
    ground.draw();
    opaque.draw();

    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE);
    if (s.shadows && !s.night) {
        // Отметка в трафарете не даёт затемнить одно место несколько раз.
        glEnable(GL_STENCIL_TEST);
        glStencilFunc(GL_EQUAL, 0, 0xff);
        glStencilOp(GL_KEEP, GL_KEEP, GL_INCR);
        set(scene, "shadow", 1);
        opaque.draw();
        set(scene, "shadow", 0);
        glDisable(GL_STENCIL_TEST);
    }
    glass.draw();
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}
Renderer::~Renderer() {
    glDeleteProgram(scene);
    glDeleteTextures(1, &maps);
}
} // namespace yard
