ДЕРЕВЕНСКИЙ ДОМИК
Макаренко А. В. О746Б, Компьютерная геометрия и графика

Сборка в Microsoft Visual Studio

УПРАВЛЕНИЕ
Стрелки влево и вправо поворачивают камеру вокруг участка.
Стрелки вверх и вниз меняют высоту камеры. W приближает, S отдаляет.
E — дверь. F — калитка. Повторное нажатие меняет направление.
N — день или вечер. T — включить или скрыть дневные тени на земле.
P — остановить или продолжить движение двери и калитки.
R — вернуть начальный вид и положение створок. Esc — выход.

Проект использует библиотеки:
- GLEW (OpenGL Extension Wrangler)
- GLFW (для создания окна)
- GLM (математика для OpenGL)
- stb_image (загрузка изображений)

ФАЙЛЫ
В папке src находятся модули программы.
main.cpp — запуск, обработка клавиш и орбитальная камера.
Scene.h и Scene.cpp — структуры данных, построение фигур и анимация.
Cottage.cpp — дом. Garden.cpp — ограда, скамья и колодец.
Nature.cpp — деревья, цветы, земля и дорожка.
Renderer.h и Renderer.cpp — буферы, загрузка ресурсов и вывод сцены.
Obj.cpp — чтение координат вершин, индексов и имён материалов из OBJ.
В shaders находятся scene.vert и scene.frag. В textures — пять PNG.

МОДЕЛИ ИЗ OPENGAMEART
Скамейка — Kenney, Furniture Kit (Furniture Pack 1.0), models/bench.obj
https://opengameart.org/content/furniture-kit
Дуб — Kenney, Nature Kit 2.1, models/tree_oak.obj
Секция забора — Kenney, Nature Kit 2.1, models/fence_simpleCenter.obj
Цветок — Kenney, Nature Kit 2.1, models/flower_purpleC.obj
https://opengameart.org/content/nature-kit
Колодец — Daniel Andersson (Daniel74), Medieval Well, models/well.obj
https://opengameart.org/content/medieval-well
Сетка Well из Well.blend переведена в OBJ с разбиением граней на треугольники.
Для крыши и досок выделены отдельные материалы. Blender для запуска не нужен.
Все пять моделей распространяются на условиях CC0 1.0.
https://creativecommons.org/publicdomain/zero/1.0/
В models сохранены файлы OBJ, MTL и тексты лицензий.
Программа читает треугольники из OBJ. Размеры задаются в Garden.cpp
и Nature.cpp, а оттенки выбраны в Obj.cpp по именам материалов usemtl.
Цветок повторяется 88 раз. Цвет лепестков меняется в Nature.cpp.
Секция забора повторяется 27 раз. Калитка построена отдельно и открывается
клавишей F. Дом и дверь сохраняют исходную геометрию из Cottage.cpp.
MTL сохранены для справки. Для запуска подключение к сети не нужно.

