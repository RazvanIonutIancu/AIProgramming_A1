#pragma once
#include "database.h"



void Game(Database& database);

void CaseSeek(Database& database, float deltaTime);
void CaseFlee(Database& database, float deltaTime);
void CaseArrive(Database& database, float deltaTime);
void CaseWander(Database& database, float deltaTime);
void CasePursue(Database& database, float deltaTime);
void CaseEvade(Database& database, float deltaTime);