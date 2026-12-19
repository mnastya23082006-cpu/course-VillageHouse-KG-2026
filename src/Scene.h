#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <vector>
#include <array>
#include <cmath>
#include <algorithm>
#include <random>
namespace yard {
using V = glm::vec3;
using UV = glm::vec2;
using M = glm::mat4;
constexpr float pi = 3.14159265f, tau = 2 * pi;
const V X(1, 0, 0), Y(0, 1, 0), Z(0, 0, 1);
inline M shift(V p) {
    return glm::translate(M(1), p);
}
inline M turn(float a, V ax = Y) {
    return glm::rotate(M(1), a, ax);
}
inline M pivot(V p, float a, V ax = Y) {
    return shift(p) * turn(a, ax) * shift(-p);
}
inline V rgb(unsigned hex) {
    return V((hex >> 16) & 255, (hex >> 8) & 255, hex & 255) / 255.f;
}
const V pink = rgb(0xF8C8D4), rose = rgb(0xD98FA5), ivory = rgb(0xFFF5EE), blush = rgb(0xFFDDE5),
        metal = rgb(0x4C393D), rock = rgb(0xb8a296), green = rgb(0x789037);
const V doorHinge(-.45f, .48f, 1.58f), gateHinge(1.48f, 0, 7.6f), well(4.8f, 0, 3.05f),
    lamp(.1f, 2.64f, 2.48f);
// Первые пять номеров совпадают со слоями текстуры.
enum Surface { Solid, Wood, Stone, Path, Grass, Iron, Window, Glow };
enum Part { Fixed, Door, Gate };
struct Vertex {
    V pos, normal, color;
    UV uv;
    float surface, part;
};
struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<unsigned> indices;
};
struct State {
    bool openDoor = false, openGate = true, night = false, paused = false, shadows = true;
    float door = 0, gate = 1;
    void tick(float dt);
};
struct Scene {
    Mesh opaque, glass, ground;
    M frame{1};
    Part part = Fixed;

    std::mt19937 engine{746};
    float randf(float a, float b) { return a + (b - a) * float(engine() >> 8) / 16777216.f; }
    Mesh &mesh(Surface s) {
        if (s == Grass || s == Path)
            return ground;
        if (s == Window)
            return glass;
        return opaque;
    }
    void point(Mesh &m, V p, V n, V c, UV uv, Surface s);
    void tri(V a, V b, V c, V color, Surface s = Solid);
    void quad(V a, V b, V c, V d, V col, Surface s = Wood, float u = 1, float v = 1);
    void box(V center, V size, V col, Surface s = Wood);
    void beam(V a, V b, float w, float h, V color, Surface s = Wood);
    void rod(V a, V b, float radius, V col, Surface s = Wood, int sides = 12, float r2 = -1);
    void oval(V center, V size, V color, Surface s = Solid, int sides = 8, int stacks = 5);
    void cottage();
    void loadObj(const char *path, V size, int copies = 1, V petals = ivory);
    void garden();
    void nature();
    void build() {
        cottage();
        garden();
        nature();
    }
};
} // namespace yard
