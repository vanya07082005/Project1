#pragma once
#include "includer.h"
#include <map>
#include "Mesh.h"
#include "PhongMaterial.h"
#include "GameObject.h"

// Типы игровых объектов
enum class GameObjectType {
    LIGHT_OBJECT,   // легкий игровой объект
    HEAVY_OBJECT,   // тяжелый игровой объект  
    BORDER_OBJECT,  // граничный игровой объект
    PLAYER,         // игровой объект для представления игрока
    BOMB,           // игровой объект для представления бомбы
    MONSTER         // игровой объект для представления монстров
};

class GameObjectFactory
{
public:
    GameObjectFactory();
    bool init(std::string filename); // загрузка из json-файла
    std::shared_ptr<GameObject> create(GameObjectType type, int x, int y);

private:
    // Меши и материалы для каждого типа объекта
    std::vector<std::shared_ptr<Mesh>> meshes;
    std::vector<std::shared_ptr<PhongMaterial>> materials;
};