#pragma once
#include "includer.h"
#include "MoveDirection.h"
// Функции симуляции
float getSimulationTime();
void cameraSimulation(float simulationTime);
void gameObjectsSimulation(float simulationTime);
void movePlayer();
void simulation();