#include "Simulation.h"  // Подключаем заголовочный файл симуляции
#include "Data.h"        // Подключаем заголовочный файл с данными (игровые объекты, карты)
#include <windows.h>     // Подключаем Windows API для работы с клавиатурой и временем

using namespace std;     // Используем стандартное пространство имен
using namespace glm;     // Используем пространство имен математической библиотеки GLM

// Константы для управления камерой и игроком
static const float ROTATION_SPEED_DEG_PER_SEC = 90.0f;  // Скорость вращения камеры в градусах в секунду
static const float ZOOM_SPEED_UNITS_PER_SEC = 20.0f;    // Скорость приближения/отдаления камеры
static const float PLAYER_MOVE_SPEED = 3.0f;            // Скорость перемещения игрока в клетках в секунду

// Функция для получения времени, прошедшего с последнего кадра
float getSimulationTime()
{
    static LARGE_INTEGER freq = {};     // Статическая переменная для частоты таймера (инициализируется нулями)
    static LARGE_INTEGER last = {};     // Статическая переменная для хранения времени последнего вызова
    LARGE_INTEGER now;                  // Переменная для текущего времени
    QueryPerformanceCounter(&now);      // Получаем текущее значение высокоточного таймера
    if (freq.QuadPart == 0) QueryPerformanceFrequency(&freq);  // Если частота еще не получена, получаем ее

    double delta = 0.0;                 // Переменная для разницы времени
    if (last.QuadPart != 0) {           // Если это не первый вызов функции
        delta = double(now.QuadPart - last.QuadPart) / double(freq.QuadPart);  // Вычисляем разницу в секундах
    }
    last = now;                         // Сохраняем текущее время для следующего вызова
    return static_cast<float>(delta);   // Возвращаем разницу времени как float
}

// Функция симуляции камеры - обрабатывает управление камерой
void cameraSimulation(float simulationTime)
{
    if (GetAsyncKeyState(VK_LEFT) & 0x8000) {  // Если нажата стрелка влево
        camera.rotateLeftRight(ROTATION_SPEED_DEG_PER_SEC * simulationTime);  // Вращаем камеру влево
    }
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000) { // Если нажата стрелка вправо
        camera.rotateLeftRight(-ROTATION_SPEED_DEG_PER_SEC * simulationTime); // Вращаем камеру вправо
    }
    if (GetAsyncKeyState(VK_UP) & 0x8000) {    // Если нажата стрелка вверх
        camera.rotateUpDown(ROTATION_SPEED_DEG_PER_SEC * simulationTime);     // Вращаем камеру вверх
    }
    if (GetAsyncKeyState(VK_DOWN) & 0x8000) {  // Если нажата стрелка вниз
        camera.rotateUpDown(-ROTATION_SPEED_DEG_PER_SEC * simulationTime);    // Вращаем камеру вниз
    }
    if ((GetAsyncKeyState(VK_ADD) & 0x8000) || (GetAsyncKeyState(VK_OEM_PLUS) & 0x8000)) {  // Если нажата + или =
        camera.zoomInOut(ZOOM_SPEED_UNITS_PER_SEC * simulationTime);          // Приближаем камеру
    }
    if ((GetAsyncKeyState(VK_SUBTRACT) & 0x8000) || (GetAsyncKeyState(VK_OEM_MINUS) & 0x8000)) {  // Если нажата - или _
        camera.zoomInOut(-ZOOM_SPEED_UNITS_PER_SEC * simulationTime);         // Отдаляем камеру
    }
}

// Функция симуляции всех игровых объектов
void gameObjectsSimulation(float simulationTime)
{
    // Проходим по всем ячейкам игрового поля 21x21
    for (int y = 0; y < 21; ++y) {              // Цикл по строкам (Y координата)
        for (int x = 0; x < 21; ++x) {          // Цикл по столбцам (X координата)
            if (mapObjects[y][x] != nullptr) {  // Если в ячейке есть игровой объект
                mapObjects[y][x]->simulate(simulationTime);  // Вызываем симуляцию для этого объекта
            }
        }
    }
}

// Функция обработки перемещения главного героя
void movePlayer()
{
    if (player == nullptr || player->isMoving()) return;  // Если игрок не существует или уже движется - выходим

    ivec2 playerPos = player->getPosition();  // Получаем текущие координаты игрока
    int px = playerPos.x;                     // X координата игрока
    int py = playerPos.y;                     // Y координата игрока

    // Проверка перемещения влево (клавиша A)
    if (GetAsyncKeyState('A') & 0x8000) {     // Если нажата клавиша A
        int targetX = px - 1;                 // Целевая X координата (слева от игрока)
        int targetY = py;                     // Целевая Y координата (та же строка)

        // Проверяем, что целевая ячейка находится в пределах карты
        if (targetX >= 0 && targetX < 21 && targetY >= 0 && targetY < 21) {
            int cellType = passabilityMap[targetY][targetX];        // Получаем тип ячейки из карты проходимости
            auto targetObject = mapObjects[targetY][targetX];       // Получаем объект в целевой ячейке

            // Случай 1: Ячейка свободна (пустая и без объектов)
            if (cellType == 0 && targetObject == nullptr) {
                mapObjects[py][px] = nullptr;           // Освобождаем текущую позицию игрока на карте объектов
                passabilityMap[py][px] = 0;             // Освобождаем текущую позицию на карте проходимости
                mapObjects[targetY][targetX] = player;  // Занимаем целевую позицию игроком на карте объектов
                passabilityMap[targetY][targetX] = 0;   // Отмечаем целевую позицию как пустую на карте проходимости
                player->move(MoveDirection::LEFT, PLAYER_MOVE_SPEED);  // Запускаем движение игрока влево
            }
            // Случай 2: В ячейке легкий объект (тип 1) и он не движется
            else if (cellType == 1 && targetObject != nullptr && !targetObject->isMoving()) {
                int objectTargetX = targetX - 1;        // Целевая позиция для толкаемого объекта (еще левее)

                // Проверяем, что позиция за объектом в пределах карты
                if (objectTargetX >= 0 && objectTargetX < 21) {
                    int behindCellType = passabilityMap[targetY][objectTargetX];    // Тип ячейки за объектом
                    auto behindObject = mapObjects[targetY][objectTargetX];         // Объект за толкаемым объектом

                    // Если ячейка за объектом свободна - можно толкать
                    if (behindCellType == 0 && behindObject == nullptr) {
                        // Освобождаем текущую позицию игрока
                        mapObjects[py][px] = nullptr;
                        passabilityMap[py][px] = 0;

                        // Освобождаем позицию толкаемого объекта
                        mapObjects[targetY][targetX] = nullptr;
                        passabilityMap[targetY][targetX] = 0;

                        // Перемещаем толкаемый объект на новую позицию
                        mapObjects[targetY][objectTargetX] = targetObject;
                        passabilityMap[targetY][objectTargetX] = 1;  // Отмечаем как легкий объект

                        // Перемещаем игрока на позицию толкаемого объекта
                        mapObjects[targetY][targetX] = player;
                        passabilityMap[targetY][targetX] = 0;        // Отмечаем как пустую (игрок не влияет на проходимость)

                        // Запускаем движение обоих объектов
                        targetObject->move(MoveDirection::LEFT, PLAYER_MOVE_SPEED);
                        player->move(MoveDirection::LEFT, PLAYER_MOVE_SPEED);
                    }
                }
            }
        }
    }
    // Проверка перемещения вправо (клавиша D) - аналогично движению влево
    else if (GetAsyncKeyState('D') & 0x8000) {
        int targetX = px + 1;  // Целевая позиция справа
        int targetY = py;

        if (targetX >= 0 && targetX < 21 && targetY >= 0 && targetY < 21) {
            int cellType = passabilityMap[targetY][targetX];
            auto targetObject = mapObjects[targetY][targetX];

            if (cellType == 0 && targetObject == nullptr) {
                mapObjects[py][px] = nullptr;
                passabilityMap[py][px] = 0;
                mapObjects[targetY][targetX] = player;
                passabilityMap[targetY][targetX] = 0;
                player->move(MoveDirection::RIGHT, PLAYER_MOVE_SPEED);
            }
            else if (cellType == 1 && targetObject != nullptr && !targetObject->isMoving()) {
                int objectTargetX = targetX + 1;  // Целевая позиция для объекта справа
                if (objectTargetX >= 0 && objectTargetX < 21) {
                    int behindCellType = passabilityMap[targetY][objectTargetX];
                    auto behindObject = mapObjects[targetY][objectTargetX];

                    if (behindCellType == 0 && behindObject == nullptr) {
                        mapObjects[py][px] = nullptr;
                        passabilityMap[py][px] = 0;

                        mapObjects[targetY][targetX] = nullptr;
                        passabilityMap[targetY][targetX] = 0;

                        mapObjects[targetY][objectTargetX] = targetObject;
                        passabilityMap[targetY][objectTargetX] = 1;

                        mapObjects[targetY][targetX] = player;
                        passabilityMap[targetY][targetX] = 0;

                        targetObject->move(MoveDirection::RIGHT, PLAYER_MOVE_SPEED);
                        player->move(MoveDirection::RIGHT, PLAYER_MOVE_SPEED);
                    }
                }
            }
        }
    }
    // Проверка перемещения вверх (клавиша W) - аналогично
    else if (GetAsyncKeyState('W') & 0x8000) {
        int targetX = px;
        int targetY = py - 1;  // Целевая позиция сверху

        if (targetX >= 0 && targetX < 21 && targetY >= 0 && targetY < 21) {
            int cellType = passabilityMap[targetY][targetX];
            auto targetObject = mapObjects[targetY][targetX];

            if (cellType == 0 && targetObject == nullptr) {
                mapObjects[py][px] = nullptr;
                passabilityMap[py][px] = 0;
                mapObjects[targetY][targetX] = player;
                passabilityMap[targetY][targetX] = 0;
                player->move(MoveDirection::UP, PLAYER_MOVE_SPEED);
            }
            else if (cellType == 1 && targetObject != nullptr && !targetObject->isMoving()) {
                int objectTargetY = targetY - 1;  // Целевая позиция для объекта сверху
                if (objectTargetY >= 0 && objectTargetY < 21) {
                    int behindCellType = passabilityMap[objectTargetY][targetX];
                    auto behindObject = mapObjects[objectTargetY][targetX];

                    if (behindCellType == 0 && behindObject == nullptr) {
                        mapObjects[py][px] = nullptr;
                        passabilityMap[py][px] = 0;

                        mapObjects[targetY][targetX] = nullptr;
                        passabilityMap[targetY][targetX] = 0;

                        mapObjects[objectTargetY][targetX] = targetObject;
                        passabilityMap[objectTargetY][targetX] = 1;

                        mapObjects[targetY][targetX] = player;
                        passabilityMap[targetY][targetX] = 0;

                        targetObject->move(MoveDirection::UP, PLAYER_MOVE_SPEED);
                        player->move(MoveDirection::UP, PLAYER_MOVE_SPEED);
                    }
                }
            }
        }
    }
    // Проверка перемещения вниз (клавиша S) - аналогично
    else if (GetAsyncKeyState('S') & 0x8000) {
        int targetX = px;
        int targetY = py + 1;  // Целевая позиция снизу

        if (targetX >= 0 && targetX < 21 && targetY >= 0 && targetY < 21) {
            int cellType = passabilityMap[targetY][targetX];
            auto targetObject = mapObjects[targetY][targetX];

            if (cellType == 0 && targetObject == nullptr) {
                mapObjects[py][px] = nullptr;
                passabilityMap[py][px] = 0;
                mapObjects[targetY][targetX] = player;
                passabilityMap[targetY][targetX] = 0;
                player->move(MoveDirection::DOWN, PLAYER_MOVE_SPEED);
            }
            else if (cellType == 1 && targetObject != nullptr && !targetObject->isMoving()) {
                int objectTargetY = targetY + 1;  // Целевая позиция для объекта снизу
                if (objectTargetY >= 0 && objectTargetY < 21) {
                    int behindCellType = passabilityMap[objectTargetY][targetX];
                    auto behindObject = mapObjects[objectTargetY][targetX];

                    if (behindCellType == 0 && behindObject == nullptr) {
                        mapObjects[py][px] = nullptr;
                        passabilityMap[py][px] = 0;

                        mapObjects[targetY][targetX] = nullptr;
                        passabilityMap[targetY][targetX] = 0;

                        mapObjects[objectTargetY][targetX] = targetObject;
                        passabilityMap[objectTargetY][targetX] = 1;

                        mapObjects[targetY][targetX] = player;
                        passabilityMap[targetY][targetX] = 0;

                        targetObject->move(MoveDirection::DOWN, PLAYER_MOVE_SPEED);
                        player->move(MoveDirection::DOWN, PLAYER_MOVE_SPEED);
                    }
                }
            }
        }
    }
}

// Главная функция симуляции, вызывается каждый кадр
void simulation()
{
    float simulationTime = getSimulationTime();  // Получаем время, прошедшее с последнего кадра
    if (simulationTime <= 0.0f) return;          // Если время не изменилось - выходим

    cameraSimulation(simulationTime);            // Обновляем состояние камеры
    gameObjectsSimulation(simulationTime);       // Обновляем состояние всех игровых объектов
    movePlayer();                                // Обрабатываем перемещение игрока
    glutPostRedisplay();                         // Сообщаем GLUT о необходимости перерисовки окна
}