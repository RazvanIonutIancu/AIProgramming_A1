#include "raylib.h"
#include "kinematicSteeringOutput.h"
#include "npc.h"
#include "kinematicSeek.h"
#include "kinematicFlee.h"
#include "kinematicArrive.h"
#include "kinematicWander.h"
#include "database.h"

//#define SEEK
//#define FLEE
//#define ARRIVE
#define WANDER



bool isLeft = true;


void Game(Database& database)
{
	float deltaTime = GetFrameTime();

	Npc targetNpc;

	if (isLeft)
	{
		targetNpc.SetPosition(Vector2{ 150.0f, SCREEN_HEIGHT * 0.5f });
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
		if (database.GetNpc(0).GetPosition().x > SCREEN_WIDTH * 0.7f)
		{
			isLeft = false;
		}

#endif // FLEE


	}
	else
	{
		targetNpc.SetPosition(Vector2{ SCREEN_WIDTH - 150.0f, SCREEN_HEIGHT * 0.5f });
		DrawCircle(targetNpc.GetPosition().x, targetNpc.GetPosition().y, 10, BLACK);

#ifndef FLEE

		// Seek
		if (database.GetNpc(0).GetPosition().x >= targetNpc.GetPosition().x - 75)
		{
			isLeft = true;
		}

#endif // !FLEE
#ifdef FLEE

		// Flee
		if (database.GetNpc(0).GetPosition().x < SCREEN_WIDTH * 0.3f)
		{
			isLeft = true;
		}

#endif // FLEE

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

#ifdef WANDER

	KinematicWander kinematicTest;
		
#endif // WANDER



	kinematicTest.SetCharacter(database.GetNpc(0));
	kinematicTest.SetTarget(targetNpc);

	database.GetNpc(0).Update(kinematicTest.GetSteering(), deltaTime);
}