#include "Scene.h"
namespace yard {
void Scene::cottage() {
    // Сруб. Проёмы формируются разрывами в рядах брёвен.
    const float half = 3.30f;
    const V center(-2, 0, -1.8f);
    for (int side = 0; side < 4; side++) {
        frame = shift(center) * turn(side * pi / 2) * shift(Z * half);
        for (int i = 0; i < 11; i++)
            box({-3.f + i * .6f, .214f, 0}, {.592f, .43f, .34f}, rock * randf(.85f, 1.15f), Stone);
        std::vector<float> windows =
            side == 0 ? std::vector<float>{-2.16f, -.46f} : std::vector<float>{-1.6f, 1.6f};
        for (int row = 0; row < 12; row++) {
            float y = .555f + .25f * row, edge = half + .19f + (row % 2) * .05f;
            float from = -edge;
            auto log = [&](float to) {
                if (to > from)
                    rod({from, y, 0}, {to, y, 0}, .142f, pink * randf(.97f, 1.06f), Wood, 16);
            };
            if (row >= 3 && row < 9)
                for (float w : windows) {
                    log(w - .54f);
                    from = w + .54f;
                }
            if (side == 0 && row < 9) {
                log(1.55f);
                from = 2.65f;
            }
            log(edge);
        }
        // Окна с прозрачными стёклами и белыми рамами.
        M wall = frame;
        for (float x : windows) {
            frame = wall * shift({x, 1.93f, .14f});
            quad({-.54f, -.74f, -.08f}, {.54f, -.74f, -.08f}, {.54f, .74f, -.08f}, {-.54f, .74f, -.08f},
                 rgb(0xaccfe4), Window);
            for (float f : {-1.f, 1.f}) {
                box({f * .551f, 0, 0}, {.135f, 1.665f, .28f}, ivory);
                box({0, f * .746f, .04f}, {1.35f, .13f, .29f}, ivory);
                box({0, f * .834f, .1f}, {1.46f, .046f, .28f}, blush);
            }
            box({0, 0, .022f}, {.048f, 1.49f, .11f}, ivory);
            box({0, .165f, .022f}, {1.06f, .065f, .11f}, ivory);
        }
        if (side % 2 == 0) {
            frame = wall;
            tri({-3.4f, 3.37f, 0}, {3.4f, 3.37f, 0}, {0, 5.72f, 0}, pink, Wood);
            box({0, 3.45f, .1f}, {6.76f, .115f, .19f}, ivory);
            // Розетка под коньком
            for (int i = 0; i < 8; i++) {
                frame = wall * shift({0, 4.52f, .105f}) * turn(i * pi / 4, Z);
                oval({0, .27f, 0}, {.105f, .205f, .066f}, ivory, Wood, 12);
            }
            frame = wall;
            rod({0, 4.52f, .10f}, {0, 4.52f, .21f}, .132f, rose, Wood, 20);
        }
    }
    frame = shift(center);
    // По одной широкой доске на каждый скат.
    for (float f : {-1.f, 1.f}) {
        beam({0, 5.74f, 0}, {f * 3.94f, 3.12f, 0}, 7.84f, .16f, rose);
        for (float z : {-3.93f, 3.93f})
            beam({0, 5.73f, z}, {f * 3.97f, 3.08f, z}, .134f, .19f, ivory);
        box({f * 3.85f, 3.1f, 0}, {.154f, .17f, 7.88f}, ivory);
    }
    rod({0, 5.79f, -4}, {0, 5.79f, 4}, .11f, rose);
    frame = M(1);
    box({-.33f, 5.25f, -1.93f}, {.66f, 1.65f, .66f}, rgb(0xb8674b), Stone);
    box({-.33f, 6.08f, -1.93f}, {.81f, .19f, .81f}, rgb(0xc97351), Stone);
    box({-.33f, 6.18f, -1.93f}, {.53f, .02f, .53f}, metal, Solid);
    // Пол, потолок и внутренняя обстановка
    box({-2, .425f, -1.8f}, {6.6f, .09f, 6.6f}, blush);
    box({-2, 3.345f, -1.8f}, {6.6f, .1f, 6.6f}, ivory);
    box({-2, .485f, -1.45f}, {2.98f, .025f, 2.14f}, rose, Solid);
    box({-2, 1.24f, -1.45f}, {2.2f, .11f, 1.13f}, ivory);
    for (float f : {-1.f, 1.f})
        for (float g : {-1.f, 1.f})
            box({-2 + .87f * f, .85f, -1.45f + .44f * g}, {.118f, .76f, .118f}, pink);
    // Дверь на петлях
    for (float f : {-1.f, 1.f})
        box({.1f + f * .593f, 1.59f, 1.54f}, {.138f, 2.34f, .3f}, ivory);
    box({.1f, 2.702f, 1.56f}, {1.44f, .14f, .34f}, ivory);
    part = Door;
    for (int i = 0; i < 7; i++)
        box({-.363f + .155f * i, 1.55f, 1.58f}, {.154f, 2.15f, .085f}, pink * randf(.9f, 1.02f));
    for (float y : {.68f, 2.42f})
        box({.1f, y, 1.64f}, {1.08f, .125f, .05f}, rose);
    beam({-.39f, .76f, 1.64f}, {.58f, 2.35f, 1.64f}, .048f, .09f, blush);
    for (float z : {1.474f, 1.693f})
        oval({.497f, 1.46f, z}, V(.066f), metal, Iron);
    part = Fixed;
    // Крыльцо со ступенями и перилами
    for (int j = 0; j < 8; j++)
        box({.1f, .383f, 1.57f + j * .172f}, {2.25f, .163f, .168f}, blush);
    for (int i = 0; i < 3; i++) {
        float h = .45f - .148f * i;
        box({.1f, h / 2, 2.95f + i * .29f}, {1.91f, h, .293f}, pink);
        box({.1f, h, 2.96f + i * .29f}, {1.99f, .054f, .32f}, blush);
    }
    for (float f : {-1.f, 1.f}) {
        float x = .1f + f * 1.013f;
        box({x, 1.48f, 2.713f}, {.153f, 2.96f, .153f}, ivory);
        for (float y : {.49f, 2.66f})
            box({x, y, 2.713f}, {.22f, .13f, .22f}, blush);
        box({x, .57f, 3.65f}, {.133f, 1.14f, .133f}, ivory);
        beam({x, 1.39f, 2.713f}, {x, 1.03f, 3.65f}, .133f, .095f, pink);
        box({x, 1.38f, 2.15f}, {.144f, .1f, 1.1f}, pink);
        for (int k = 0; k < 6; k++) {
            float z = 1.71f + .162f * k;
            rod({x, .43f, z}, {x, 1.37f, z}, .038f, ivory);
        }
        beam({x, 2.37f, 2.713f}, {x - .41f * f, 2.788f, 2.713f}, .089f, .094f, ivory);
    }
    box({.1f, 2.95f, 2.22f}, {2.64f, .16f, 1.76f}, rose);
    box({.1f, 2.814f, 2.96f}, {2.6f, .126f, .18f}, ivory);
    oval(lamp, {.14f, .22f, .14f}, ivory, Glow);
}
} // namespace yard
