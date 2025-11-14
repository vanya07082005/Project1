#pragma once
#include "GraphicObject.h"
#include <glm/glm.hpp>
#include "MoveDirection.h"

class GameObject
{
public:
    // конструктор
    GameObject();
    // установка используемого графического объекта
    void setGraphicObject(const GraphicObject& graphicObject);
    // установка логических координат
    void setPosition(int x, int y);
    void setPosition(glm::ivec2 position);
    // получение текущих логических координат
    glm::ivec2 getPosition();
    // начать движение в выбранном направлении
    void move(MoveDirection direction, float speed = 3.0f);
    // проверка на то, что объект в насто€щий момент движетс€
    bool isMoving();
    // симул€ци€ игрового объекта
    void simulate(float sec);
    // вывод игрового объекта на экран
    void draw();

private:
    // графический объект
    GraphicObject graphicObject;
    // логические координаты игрового объекта
    glm::ivec2 position;
    // состо€ние объекта
    MoveDirection sost;
    // прогресс в перемещении
    float progress;
    // скорость перемещени€
    float speed;
};