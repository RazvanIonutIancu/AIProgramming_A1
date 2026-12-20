#pragma once
#include "npc.h"
#include <vector>




class Database
{
	std::vector<Npc> npcs = {};

public:
	void AddNpc();
	Npc& GetNpc(int index);
};
