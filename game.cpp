#include "raylib.h"
#include "kinematicSteeringOutput.h"
#include "npc.h"
#include "kinematicSeek.h"
#include "database.h"



bool isLeft = true;


void Game(Database& database)
{
	float deltaTime = GetFrameTime();

	Npc targetNpc;

	if (isLeft)
	{
		targetNpc.SetPosition(Vector2{ 50, 540 });
		DrawCircle(targetNpc.GetPosition().x, targetNpc.GetPosition().y, 10, BLACK);
		if (database.GetNpc(0).GetPosition().x <= targetNpc.GetPosition().x)
		{
			isLeft = false;
		}
	}
	else
	{
		targetNpc.SetPosition(Vector2{ 1870, 540 });
		DrawCircle(targetNpc.GetPosition().x, targetNpc.GetPosition().y, 10, BLACK);
		if (database.GetNpc(0).GetPosition().x >= targetNpc.GetPosition().x)
		{
			isLeft = true;
		}
	}


	KinematicSeek kinSeek;
	kinSeek.SetCharacter(database.GetNpc(0));
	kinSeek.SetTarget(targetNpc);

	database.GetNpc(0).Update(kinSeek.GetSteering(), deltaTime);
}