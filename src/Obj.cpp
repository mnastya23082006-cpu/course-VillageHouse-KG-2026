#include "Scene.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace yard {
// В наших OBJ индексы положительные. Грани заданы тройками v или v/vt/vn.
// Цвет выбираем по имени материала, а нормаль грани вычисляет Scene::tri.
void Scene::loadObj(const char *path, V size, int copies, V petals) {
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error(std::string("Cannot open ") + path);
    std::vector<V> vertices;
    V lo(0), hi(0), color = pink;
    Surface material = Wood;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream row(line);
        std::string tag;
        row >> tag;
        if (tag == "v") {
            V p;
            if (!(row >> p.x >> p.y >> p.z))
                throw std::runtime_error("Invalid OBJ vertex");
            if (vertices.empty())
                lo = hi = p;
            lo = glm::min(lo, p);
            hi = glm::max(hi, p);
            vertices.push_back(p);
        } else if (tag == "usemtl") {
            std::string name;
            row >> name;
            material = Solid;
            if (name == "leafsGreen")
                color = rgb(0x74b752);
            else if (name == "grass")
                color = rgb(0x599a47);
            else if (name == "colorPurple")
                color = petals;
            else if (name == "colorWhite")
                color = rgb(0xffcf4b);
            else if (name == "WellWater")
                color = rgb(0x65acbb);
            else if (name == "Rope2")
                color = rgb(0xab7853);
            else if (name == "Metal") {
                material = Iron;
                color = rgb(0x837880);
            } else if (name == "Bricks") {
                material = Stone;
                color = rgb(0xceb8ad);
            } else {
                material = Wood;
                if (name == "woodBark")
                    color = rgb(0xedd8c8);
                else if (name == "woodDark" || name == "Wood2")
                    color = ivory;
                else if (name == "Roof")
                    color = rose;
                else
                    color = pink;
            }
        } else if (tag == "f") {
            // Начало локальных координат — центр основания модели.
            V base((lo.x + hi.x) / 2, lo.y, (lo.z + hi.z) / 2);
            V extent = hi - lo;
            if (extent.x <= 0 || extent.y <= 0 || extent.z <= 0)
                throw std::runtime_error("Invalid OBJ size");
            V p[3];
            for (int i = 0; i < 3; i++) {
                std::string token;
                row >> token;
                int index = std::stoi(token.substr(0, token.find('/'))) - 1;
                p[i] = (vertices.at(index) - base) * size / extent;
            }
            // В исходных файлах встречаются вырожденные треугольники.
            if (glm::length(glm::cross(p[1] - p[0], p[2] - p[0])) <= 1e-8f)
                continue;
            // Вдоль каждой стороны участка повторяем секцию по локальной оси X.
            for (int i = 0; i < copies; ++i) {
                V offset = X * (size.x * i);
                tri(p[0] + offset, p[1] + offset, p[2] + offset, color, material);
            }
        }
    }
}
} // namespace yard
