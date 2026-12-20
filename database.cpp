#include "npc.h"
#include <vector>
#include "database.h"



void Database::AddNpc()
{
	Npc npc;

	npcs.push_back(npc);
}


Npc& Database::GetNpc(int index)
{
	return npcs[index];
}