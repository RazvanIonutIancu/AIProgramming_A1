#include "raylib.h"
#include "kinematicSteeringOutput.h"
#include "npc.h"
#include "kinematicSeek.h"
#include "kinematicLinearSeek.h"
#include "kinematicFlee.h"
#include "kinematicArrive.h"
#include "kinematicWander.h"
#include "kinematicPursue.h"
#include "kinematicEvade.h"
#include "database.h"

//#define SEEK
//#define FLEE
//#define ARRIVE
//#define WANDER

//#define PURSUE
#define EVADE



bool isLeft = false;

bool firstFrame = true;

#if !defined(PURSUE) && !defined(EVADE)  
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
#endif // !PURSUE !EVADE







#if defined(PURSUE)
void Game(Database& database)
{
	float deltaTime = GetFrameTime();
	Npc targetPos;




	if (isLeft)
	{
		targetPos.SetPosition(Vector2(SCREEN_WIDTH * 0.1f, SCREEN_HEIGHT * 0.1f));
		if (database.GetNpc(1).GetPosition().x <= targetPos.GetPosition().x)
		{
			isLeft = false;
		}
	}
	else
	{
		targetPos.SetPosition(Vector2(SCREEN_WIDTH * 0.9f, SCREEN_HEIGHT * 0.1f));
		if (database.GetNpc(1).GetPosition().x >= targetPos.GetPosition().x)
		{
			isLeft = true;
		}
	}

	// Make the targetnpc move continuously
	KinematicLinearSeek seekTargetNpc = KinematicLinearSeek(database.GetNpc(1), targetPos);
	database.GetNpc(1).Update(seekTargetNpc.GetSteering(), deltaTime);


	// Pursue the targetNpc
	KinematicPursue pursue;
	pursue.SetCharacter(database.GetNpc(0));
	pursue.SetTarget(database.GetNpc(1));


	database.GetNpc(0).Update(pursue.GetSteering(), deltaTime);

}
#endif








#if defined(EVADE)
void Game(Database& database)
{
	float deltaTime = GetFrameTime();
	Npc targetPos;




	if (isLeft)
	{
		targetPos.SetPosition(Vector2(SCREEN_WIDTH * 0.1f, SCREEN_HEIGHT * 0.1f));
		if (database.GetNpc(1).GetPosition().x <= targetPos.GetPosition().x)
		{
			isLeft = false;
		}
	}
	else
	{
		targetPos.SetPosition(Vector2(SCREEN_WIDTH * 0.9f, SCREEN_HEIGHT * 0.1f));
		if (database.GetNpc(1).GetPosition().x >= targetPos.GetPosition().x)
		{
			isLeft = true;
		}
	}

	// Make the targetnpcchase the main npc
	KinematicArrive arriveTargetNpc;
	arriveTargetNpc.SetCharacter(database.GetNpc(1));
	arriveTargetNpc.SetTarget(database.GetNpc(0));
	database.GetNpc(1).Update(arriveTargetNpc.GetSteering(), deltaTime);


	// Evade the targetNpc
	if (firstFrame)
	{
		database.GetNpc(0).SetPosition(Vector2(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f));
		firstFrame = false;
	}
	KinematicEvade evade = KinematicEvade(database.GetNpc(0), database.GetNpc(1));



	database.GetNpc(0).Update(evade.GetSteering(), deltaTime);

}
#endif