#pragma once
#include <GL/glew.h>
#include "Scene.h"
namespace yard {
struct GPUModel {
    GLuint vao = 0, vbo = 0, ebo = 0;
    GLsizei count = 0;
    void upload(const Mesh &mesh);
    void draw() const;
    ~GPUModel();
};
class Renderer {
    GPUModel opaque, glass, ground;
    GLuint scene = 0, maps = 0;
    void loadMaps();

  public:
    void init();
    void draw(int w, int h, const M &projection, const M &view, V eye, const State &state);
    ~Renderer();
};
} // namespace yard
