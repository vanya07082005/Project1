#define _CRT_SECURE_NO_WARNINGS

#include "GameObjectFactory.h"
#include "rapidjson/document.h"
#include "rapidjson/filereadstream.h"
#include <iostream>
#include <cstdio>

using namespace std;
using namespace rapidjson;

GameObjectFactory::GameObjectFactory()
{
    // Инициализируем векторы для 6 типов объектов
    meshes.resize(6);
    materials.resize(6);
}

bool GameObjectFactory::init(std::string filename)
{
    // Открываем файл
    FILE* fp = fopen(filename.c_str(), "r");
    if (!fp) {
        cerr << "Cannot open json file: " << filename << endl;
        return false;
    }

    char readBuffer[65536];
    FileReadStream is(fp, readBuffer, sizeof(readBuffer));

    Document document;
    document.ParseStream(is);
    fclose(fp);

    if (document.HasParseError()) {
        cerr << "Error parsing json file: " << filename << endl;
        return false;
    }

    // Маппинг имен объектов в enum
    map<string, GameObjectType> typeMap = {
        {"LightObject", GameObjectType::LIGHT_OBJECT},
        {"HeavyObject", GameObjectType::HEAVY_OBJECT},
        {"BorderObject", GameObjectType::BORDER_OBJECT},
        {"Player", GameObjectType::PLAYER},
        {"Bomb", GameObjectType::BOMB},
        {"Monster", GameObjectType::MONSTER}
    };

    // Загружаем данные для каждого типа объекта
    for (const auto& pair : typeMap) {
        const string& typeName = pair.first;
        GameObjectType type = pair.second;
        int index = static_cast<int>(type);

        if (!document.HasMember(typeName.c_str())) {
            cerr << "Json file does not have member: " << typeName << endl;
            continue;
        }

        const Value& obj = document[typeName.c_str()];
        if (!obj.IsObject()) {
            cerr << typeName << " is not an object" << endl;
            continue;
        }

        // Загрузка меша
        if (!obj.HasMember("mesh") || !obj["mesh"].IsString()) {
            cerr << typeName << " does not have a string member 'mesh'" << endl;
            continue;
        }

        string meshPath = obj["mesh"].GetString();
        auto mesh = make_shared<Mesh>();
        mesh->load(meshPath);
        meshes[index] = mesh;

        // Загрузка материала
        if (!obj.HasMember("material") || !obj["material"].IsObject()) {
            cerr << typeName << " does not have an object member 'material'" << endl;
            continue;
        }

        const Value& mat = obj["material"];
        auto material = make_shared<PhongMaterial>();

        // Загружаем компоненты материала
        if (mat.HasMember("ambient") && mat["ambient"].IsArray()) {
            const Value& ambient = mat["ambient"];
            if (ambient.Size() >= 3) {
                material->setAmbient(glm::vec4(
                    ambient[0].GetFloat(),
                    ambient[1].GetFloat(),
                    ambient[2].GetFloat(),
                    ambient.Size() > 3 ? ambient[3].GetFloat() : 1.0f
                ));
            }
        }

        if (mat.HasMember("diffuse") && mat["diffuse"].IsArray()) {
            const Value& diffuse = mat["diffuse"];
            if (diffuse.Size() >= 3) {
                material->setDiffuse(glm::vec4(
                    diffuse[0].GetFloat(),
                    diffuse[1].GetFloat(),
                    diffuse[2].GetFloat(),
                    diffuse.Size() > 3 ? diffuse[3].GetFloat() : 1.0f
                ));
            }
        }

        if (mat.HasMember("specular") && mat["specular"].IsArray()) {
            const Value& specular = mat["specular"];
            if (specular.Size() >= 3) {
                material->setSpecular(glm::vec4(
                    specular[0].GetFloat(),
                    specular[1].GetFloat(),
                    specular[2].GetFloat(),
                    specular.Size() > 3 ? specular[3].GetFloat() : 1.0f
                ));
            }
        }

        if (mat.HasMember("emission") && mat["emission"].IsArray()) {
            const Value& emission = mat["emission"];
            if (emission.Size() >= 3) {
                material->setEmission(glm::vec4(
                    emission[0].GetFloat(),
                    emission[1].GetFloat(),
                    emission[2].GetFloat(),
                    emission.Size() > 3 ? emission[3].GetFloat() : 1.0f
                ));
            }
        }

        if (mat.HasMember("shininess") && mat["shininess"].IsNumber()) {
            material->setShininess(mat["shininess"].GetFloat());
        }

        materials[index] = material;

        cout << "Loaded " << typeName << ": " << meshPath << endl;
    }

    return true;
}

std::shared_ptr<GameObject> GameObjectFactory::create(GameObjectType type, int x, int y)
{
    int index = static_cast<int>(type);

    if (index < 0 || index >= meshes.size() || !meshes[index] || !materials[index]) {
        cerr << "Cannot create object of type " << index << " - not initialized" << endl;
        return nullptr;
    }

    auto gameObject = make_shared<GameObject>();
    GraphicObject graphicObject;

    graphicObject.setMesh(meshes[index]);
    graphicObject.setMaterial(materials[index]);

    gameObject->setGraphicObject(graphicObject);
    gameObject->setPosition(x, y);

    return gameObject;
}