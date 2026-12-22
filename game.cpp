#include "raylib.h"
#include "kinematicSteeringOutput.h"
#include "npc.h"
#include "kinematicSeek.h"
#include "kinematicFlee.h"
#include "kinematicArrive.h"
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

		// Seek
		if (database.GetNpc(0).GetPosition().x <= targetNpc.GetPosition().x + 75)
		{
			isLeft = false;
		}

		// Flee
		//if (database.GetNpc(0).GetPosition().x > 1500)
		//{
		//	isLeft = false;
		//}

	}
	else
	{
		targetNpc.SetPosition(Vector2{ 1870, 540 });
		DrawCircle(targetNpc.GetPosition().x, targetNpc.GetPosition().y, 10, BLACK);

		// Seek
		if (database.GetNpc(0).GetPosition().x >= targetNpc.GetPosition().x - 75)
		{
			isLeft = true;
		}

		// Flee
		//if (database.GetNpc(0).GetPosition().x < 400)
		//{
		//	isLeft = true;
		//}
	}


	//KinematicSeek kinematicTest;
	//KinematicFlee kinematicTest;
	KinematicArrive kinematicTest;

	kinematicTest.SetCharacter(database.GetNpc(0));
	kinematicTest.SetTarget(targetNpc);

	database.GetNpc(0).Update(kinematicTest.GetSteering(), deltaTime);
}