#include "Data.h"

using namespace glm;
using namespace std;

// Карта проходимости
int passabilityMap[21][21] = {
    {3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3},
    {3,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,2,0,0,0,3},
    {3,0,2,1,2,0,2,0,2,2,2,1,2,0,2,0,2,0,2,2,3},
    {3,0,2,0,2,0,0,0,2,0,2,0,0,0,2,0,1,0,0,0,3},
    {3,0,1,0,2,2,1,2,2,0,2,0,2,2,2,1,2,0,2,0,3},
    {3,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,2,0,2,0,3},
    {3,0,2,2,1,1,2,0,2,0,2,2,2,2,2,0,2,2,2,0,3},
    {3,0,2,0,0,0,2,0,2,0,0,0,0,0,2,0,0,0,0,0,3},
    {3,0,2,0,2,2,2,0,2,0,2,2,1,2,2,2,1,2,2,0,3},
    {3,0,0,0,2,0,0,0,2,0,2,0,0,0,0,0,0,0,1,0,3},
    {3,2,2,2,2,0,2,2,2,0,2,0,2,2,2,2,2,2,2,0,3},
    {3,0,0,0,2,0,0,0,1,0,2,0,0,0,2,0,0,0,0,0,3},
    {3,0,2,0,2,2,2,0,2,1,2,0,2,2,2,0,2,2,2,2,3},
    {3,0,2,0,0,0,2,0,0,0,2,0,0,0,2,0,2,0,0,0,3},
    {3,2,2,2,2,0,2,2,2,0,2,2,2,0,1,0,2,2,2,0,3},
    {3,0,0,0,0,0,2,0,2,0,0,0,2,0,1,0,0,0,2,0,3},
    {3,0,2,0,2,1,2,0,2,0,2,2,2,0,2,2,2,0,2,0,3},
    {3,0,1,0,1,0,0,0,0,0,2,0,0,0,2,0,0,0,0,0,3},
    {3,0,2,1,2,0,2,2,2,2,2,0,2,0,2,0,2,2,2,2,3},
    {3,0,0,0,0,0,0,0,0,0,0,0,2,0,2,0,0,0,0,0,3},
    {3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3}
};

// Фабрика и игровые объекты
GameObjectFactory gameObjectFactory;
shared_ptr<GameObject> mapObjects[21][21];
shared_ptr<GameObject> player;

// Графические объекты
GraphicObject planeGraphicObject;
Camera camera;
Light light;

void initData()
{
    // Инициализация фабрики из JSON-файла
    if (!gameObjectFactory.init("data/GameObjectsDescription.json")) {
        cerr << "Failed to initialize GameObjectFactory" << endl;
        return;
    }

    // Создание игровых объектов по карте проходимости
    for (int y = 0; y < 21; ++y) {
        for (int x = 0; x < 21; ++x) {
            int objectType = passabilityMap[y][x];
            switch (objectType) {
            case 1:
                mapObjects[y][x] = gameObjectFactory.create(GameObjectType::LIGHT_OBJECT, x, y);
                break;
            case 2:
                mapObjects[y][x] = gameObjectFactory.create(GameObjectType::HEAVY_OBJECT, x, y);
                break;
            case 3:
                mapObjects[y][x] = gameObjectFactory.create(GameObjectType::BORDER_OBJECT, x, y);
                break;
            default:
                mapObjects[y][x] = nullptr;
                break;
            }
        }
    }

    // Создание игрока
    player = gameObjectFactory.create(GameObjectType::PLAYER, 19, 1);

    // Инициализация плоскости основания
    auto planeMesh = make_shared<Mesh>();
    planeMesh->load("data/meshes/HighPolyPlane.obj");
    planeGraphicObject.setMesh(planeMesh);

    auto planeMaterial = make_shared<PhongMaterial>();
    planeMaterial->setAmbient(glm::vec4(0.3f, 0.3f, 0.3f, 1.0f));
    planeMaterial->setDiffuse(glm::vec4(0.7f, 0.7f, 0.7f, 1.0f));
    planeMaterial->setSpecular(glm::vec4(0.8f, 0.8f, 0.8f, 1.0f));
    planeMaterial->setShininess(30.0f);
    planeGraphicObject.setMaterial(planeMaterial);
    planeGraphicObject.setPosition(vec3(0.0f, -0.5f, 0.0f));
    
    // Настройка камеры
    //camera.setPosition(vec3(0.0f, 8.0f, 12.0f));
    camera.setPosition(vec3(0.0f, 50.0f, 1.0f));


    // Настройка источника света
    light.setPosition(vec3(20.0f, 20.0f, 15.0f));
    light.setAmbient(vec4(0.3f, 0.3f, 0.3f, 1.0f));
    light.setDiffuse(vec4(1.0f, 1.0f, 1.0f, 1.0f));
    light.setSpecular(vec4(1.0f, 1.0f, 1.0f, 1.0f));
}
