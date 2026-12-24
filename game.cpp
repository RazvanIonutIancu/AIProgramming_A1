#include "raylib.h"
#include "kinematicSteeringOutput.h"
#include "npc.h"
#include "kinematicSeek.h"
#include "kinematicFlee.h"
#include "kinematicArrive.h"
#include "database.h"

//#define SEEK
//#define FLEE
#define ARRIVE



bool isLeft = true;


void Game(Database& database)
{
	float deltaTime = GetFrameTime();

	Npc targetNpc;

	if (isLeft)
	{
		targetNpc.SetPosition(Vector2{ 50, 540 });
		DrawCircle(targetNpc.GetPosition().x, targetNpc.GetPosition().y, 10, BLACK);

#ifndef FLEE

		// Seek
		if (database.GetNpc(0).GetPosition().x <= targetNpc.GetPosition().x + 75)
		{
			isLeft = false;
		}

#endif // !FLEE


#ifdef FLEE
		// Flee
		if (database.GetNpc(0).GetPosition().x > 1500)
		{
			isLeft = false;
		}

#endif // FLEE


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

#ifdef SEEK
	KinematicSeek kinematicTest;
#endif // SEEK

#ifdef FLEE
	KinematicFlee kinematicTest;
#endif // FLEE

#ifdef ARRIVE
	KinematicArrive kinematicTest;
#endif // ARRIVE

	kinematicTest.SetCharacter(database.GetNpc(0));
	kinematicTest.SetTarget(targetNpc);

	database.GetNpc(0).Update(kinematicTest.GetSteering(), deltaTime);
}