#include "Scene.h"
namespace yard {
void Scene::garden() {
    // Пять прямых участков ограды. На фасаде оставляем проём для калитки.
    auto fence = [&](V a, V b, int count) {
        V d = b - a;
        float width = glm::length(d) / count;
        frame = shift(a + d / (2.f * count)) * turn(atan2f(-d.z, d.x));
        loadObj("models/fence_simpleCenter.obj", {width, 1.12f, .17f}, count);
    };
    fence({-8, 0, 7.6f}, {1.38f, 0, 7.6f}, 4);
    fence({3.30f, 0, 7.6f}, {8, 0, 7.6f}, 2);
    fence({-8, 0, -7.915f}, {-8, 0, 7.515f}, 7);
    fence({8, 0, 7.515f}, {8, 0, -7.915f}, 7);
    fence({8, 0, -8}, {-8, 0, -8}, 7);
    // Два неподвижных столбика и отдельная подвижная створка.
    frame = M(1);
    for (float x : {1.37f, 3.31f}) {
        box({x, .63f, 7.6f}, {.17f, 1.26f, .19f}, ivory);
        box({x, 1.26f, 7.6f}, {.24f, .07f, .25f}, blush);
    }
    auto slat = [&](float x, float h, float w, V color) {
        box({x, h * .5f, 0}, {w, h, .077f}, color);
        for (float f : {-1.f, 1.f}) {
            V a(x - f * w * .5f, h, f * .0385f), b(x + f * w * .5f, h, f * .0385f),
                c(x, h + .109f, f * .0385f);
            tri(a, b, c, color, Wood);
            quad(b, b - Z * f * .077f, c - Z * f * .077f, c, color);
        }
    };
    frame = shift(gateHinge);
    part = Gate;
    for (int i = 0; i < 8; i++) {
        float u = (i + .5f) / 8;
        slat(1.7f * u, 1.07f + .16f * sinf(pi * u), .203f, blush * randf(.92f, 1.f));
    }
    beam({.09f, .26f, .061f}, {1.61f, .93f, .061f}, .046f, .125f, ivory);
    for (float y : {.24f, .95f}) {
        box({.85f, y, .09f}, {1.706f, .124f, .076f}, ivory);
        box({.09f, y, .135f}, {.21f, .084f, .022f}, metal, Iron);
        for (float x : {.045f, .155f, 1.63f})
            oval({x, y, .152f}, V(.024f), metal, Iron);
    }
    oval({1.57f, .69f, .12f}, V(.078f), metal, Iron);
    part = Fixed;
    // Спинка модели находится со стороны локальной оси +Z.
    frame = shift({-3.59f, 0, 2.77f}) * turn(pi + .16f);
    loadObj("models/bench.obj", {2.19f, 1.08f, .73f});
    // Ручка выступает справа, поэтому центр основания смещён от центра габаритов.
    frame = shift(well) * turn(-.38f) * shift(X * .16f);
    loadObj("models/well.obj", {2.08f, 2.78f, 1.83f});
    frame = M(1);
}
} // namespace yard
