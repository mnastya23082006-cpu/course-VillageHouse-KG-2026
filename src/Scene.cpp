#include "Scene.h"
namespace yard {
// Каждое движение ограничено начальным и конечным положениями.
void State::tick(float dt) {
    if (paused)
        return;
    door = glm::clamp(door + (openDoor ? dt : -dt) * 1.25f, 0.f, 1.f);
    gate = glm::clamp(gate + (openGate ? dt : -dt), 0.f, 1.f);
}
void Scene::point(Mesh &m, V p, V n, V c, UV uv, Surface s) {
    m.vertices.push_back({V(frame * glm::vec4(p, 1)), glm::mat3(frame) * n, c, uv, float(s), float(part)});
}
void Scene::tri(V a, V b, V c, V color, Surface s) {
    Mesh &m = mesh(s);
    unsigned i = (unsigned)m.vertices.size();
    V n = glm::normalize(glm::cross(b - a, c - a));
    point(m, a, n, color, {0, 0}, s);
    point(m, b, n, color, {1, 0}, s);
    point(m, c, n, color, {.5, 1}, s);
    m.indices.insert(m.indices.end(), {i, i + 1, i + 2});
}
void Scene::quad(V a, V b, V c, V d, V col, Surface s, float u, float v) {
    Mesh &m = mesh(s);
    unsigned i = (unsigned)m.vertices.size();
    V n = glm::normalize(glm::cross(b - a, d - a));
    point(m, a, n, col, {0, 0}, s);
    point(m, b, n, col, {u, 0}, s);
    point(m, c, n, col, {u, v}, s);
    point(m, d, n, col, {0, v}, s);
    m.indices.insert(m.indices.end(), {i, i + 1, i + 2, i, i + 2, i + 3});
}
void Scene::box(V center, V size, V col, Surface s) {
    for (int i = 0; i < 3; i++) {
        V n(0), a(0), b(0);
        int j = (i + 1) % 3, k = (i + 2) % 3;
        n[i] = .5f * size[i];
        a[j] = .5f * size[j];
        b[k] = .5f * size[k];
        if (size[j] < size[k]) {
            std::swap(a, b);
            a = -a;
        }
        float u = glm::length(a), v = glm::length(b) * 2;
        for (float f : {-1.f, 1.f}) {
            V p = center + f * n, t = f * a;
            quad(p - t - b, p + t - b, p + t + b, p - t + b, col, s, u, v);
        }
    }
}
void Scene::beam(V a, V b, float w, float h, V color, Surface s) {
    V d = glm::normalize(b - a), z = glm::normalize(glm::cross(d, std::abs(d.y) > .99f ? Z : Y));
    M saved = frame;
    frame = frame * shift((a + b) * .5f) * M(glm::mat3(d, glm::cross(z, d), z));
    box(V(0), {glm::length(b - a), h, w}, color, s);
    frame = saved;
}
void Scene::rod(V a, V b, float r, V col, Surface s, int sides, float r2) {
    if (r2 < 0)
        r2 = r;
    V axis = glm::normalize(b - a), p = glm::normalize(glm::cross(axis, std::abs(axis.y) > .95f ? Z : Y)),
      q = glm::cross(axis, p);
    Mesh &m = mesh(s);
    unsigned base = (unsigned)m.vertices.size();
    float len = glm::length(b - a);
    for (int j = 0; j <= sides; j++) {
        float t = float(j) / sides, angle = tau * t;
        V side = p * cosf(angle) + q * sinf(angle), normal = glm::normalize(side + axis * ((r - r2) / len));
        UV uv(.5f + .5f * cosf(angle), .5f + .5f * sinf(angle));
        Surface cap = s;
        point(m, a + r * side, normal, col, {0, t}, s);
        point(m, b + r2 * side, normal, col, {len * .48f, t}, s);
        point(m, a + r * side, -axis, col, uv, cap);
        point(m, b + r2 * side, axis, col, uv, cap);
        unsigned i = base + 4 * j;
        if (j)
            m.indices.insert(m.indices.end(), {i - 4, i, i + 1, i - 4, i + 1, i - 3});
        if (j >= 2 && j < sides)
            m.indices.insert(m.indices.end(), {base + 2, i + 2, i - 2, base + 3, i - 1, i + 3});
    }
}
void Scene::oval(V center, V size, V color, Surface s, int sides, int stacks) {
    Mesh &m = mesh(s);
    unsigned start = (unsigned)m.vertices.size();
    for (int j = 0; j <= stacks; j++)
        for (int i = 0; i <= sides; i++) {
            float u = float(i) / sides, v = float(j) / stacks, t = pi * (v - .5f);
            V n(cosf(u * tau) * cosf(t), sinf(t), sinf(u * tau) * cosf(t));
            point(m, center + n * size, glm::normalize(n / size), color, {u, v}, s);
            if (i && j) {
                unsigned d = start + j * (sides + 1) + i, b = d - sides - 1;
                m.indices.insert(m.indices.end(), {b - 1, d - 1, d, b - 1, d, b});
            }
        }
}
} // namespace yard
