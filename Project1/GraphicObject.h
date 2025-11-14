#pragma once
#include "includer.h"
#include "PhongMaterial.h"
#include "Mesh.h"
#include <memory>

class GraphicObject
{
public:
    // Конструктор
    GraphicObject();

    // Установка и получение позиции объекта
    void setPosition(glm::vec3 position);
    glm::vec3 getPosition();

    // Установка и получения угла поворота в градусах
    void setAngle(float grad);
    float getAngle();

    // Установка используемого материала
    void setMaterial(std::shared_ptr<PhongMaterial> material);

    // Установка используемого меша
    void setMesh(std::shared_ptr<Mesh> mesh);

    // Вывести объект
    void draw();

private:
    // Позиция объекта в глобальной системе координат
    glm::vec3 position;
    // Угол поворота в горизонтальной плоскости (в градусах)
    float angle;
    // Матрица модели (расположение объекта)
    GLfloat modelMatrix[16];
    // Используемый материал
    std::shared_ptr<PhongMaterial> material;
    // Используемый меш
    std::shared_ptr<Mesh> mesh;

private:
    // расчет матрицы modelMatrix на основе position и angle
    void recalculateModelMatrix();
};