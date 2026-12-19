#include "Scene.h"
namespace yard {
void Scene::nature() {
    quad({-55, 0, -55}, {-55, 0, 55}, {55, 0, 55}, {55, 0, -55}, rgb(0x91bb65), Grass, 43, 43);
    // Две полосы ведут от крыльца к калитке и дальше за ограду.
    quad({-.72f, .006f, 3.36f}, {1.52f, .006f, 7.6f}, {3.16f, .006f, 7.6f}, {.92f, .006f, 3.36f},
         rgb(0xf0cd9d), Path, 1, 3);
    quad({1.52f, .006f, 7.6f}, {1.52f, .006f, 18}, {3.16f, .006f, 18}, {3.16f, .006f, 7.6f}, rgb(0xf0cd9d),
         Path, 1, 6);

    // Один файл дуба используется для четырёх деревьев разной высоты.
    auto tree = [&](V root, float h) {
        frame = shift(root);
        loadObj("models/tree_oak.obj", {h * .455f, h, h * .525f});
        frame = M(1);
    };
    tree({-5.86f, 0, 4.35f}, 6.6f);
    tree({6.69f, 0, 4.48f}, 7.38f);
    tree({-6.83f, 0, -5.8f}, 6.1f);
    tree({4, 0, -5.7f}, 7.1f);
    for (int i = 0; i < 26; i++) {
        float a = tau * i / 26;
        oval({24 * cosf(a), -1, 24 * sinf(a)}, {5, randf(2, 4), 5}, rgb(0x8cbe77), Solid, 10, 6);
    }

    // Один OBJ для всех клумб. Меняются высота, поворот и цвет лепестков.
    const V colors[] = {rgb(0xfffcf8), rgb(0xff7cb2), rgb(0xa370e3)};
    auto flower = [&](V p, int type) {
        frame = shift(p) * turn(randf(-.5f, .5f)) * turn(.17f, X);
        loadObj("models/flower_purpleC.obj", {.34f, randf(.38f, .60f), .31f}, 1, colors[type]);
    };
    for (int i = 0; i < 12; i++) {
        float u = i / 12.f;
        for (float side : {-1.f, 1.f})
            flower({.1f + 2.24f * u + 1.15f * side, 0, 3.7f + 4 * u}, i % 3);
    }
    for (int i = 0; i < 32; i++) {
        float a = tau * i / 32;
        flower(well + 1.24f * V(cosf(a), 0, sinf(a)), i % 3);
        flower({-5.06f + .30f * (i % 8) + randf(-.04f, .04f), 0, 3.94f + .31f * (i / 8) + randf(-.04f, .04f)},
               i % 3);
    }
    frame = M(1);
}
} // namespace yard
