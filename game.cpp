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
#include "game.h"

//#define SEEK
//#define FLEE
//#define ARRIVE
//#define WANDER

//#define PURSUE
//#define EVADE


bool isLeft = false;
bool firstFrame = true;
float counter = 0.0f;


float textPositionX = SCREEN_WIDTH / 6.0f;
float textOffsetX = 0.3f;
float textPositionY = SCREEN_HEIGHT * 0.95f;

enum ShowcaseType
{
	SEEK,
	FLEE,
	ARRIVE,
	WANDER,
	PURSUE,
	EVADE
};

ShowcaseType showcaseType = SEEK;






void Game(Database& database)
{
	float deltaTime = GetFrameTime();



	DrawText("1. Seek", textPositionX * textOffsetX, textPositionY, 30, BLACK);
	DrawText("2. Flee", textPositionX * (textOffsetX + 1.0f), textPositionY, 30, BLACK);
	DrawText("3. Arrive", textPositionX * (textOffsetX + 2.0f), textPositionY, 30, BLACK);
	DrawText("4. Wander", textPositionX * (textOffsetX + 3.0f), textPositionY, 30, BLACK);
	DrawText("5. Pursue", textPositionX * (textOffsetX + 4.0f), textPositionY, 30, BLACK);
	DrawText("6. Evade", textPositionX * (textOffsetX + 5.0f), textPositionY, 30, BLACK);

	int key = GetKeyPressed();


	switch (key)
	{
		case KEY_ONE:
			showcaseType = SEEK;
			firstFrame = true;
			break;

		case KEY_TWO:
			showcaseType = FLEE;
			firstFrame = true;
			break;

		case KEY_THREE:
			showcaseType = ARRIVE;
			firstFrame = true;
			break;

		case KEY_FOUR:
			showcaseType = WANDER;
			firstFrame = true;
			break;

		case KEY_FIVE:
			showcaseType = PURSUE;
			firstFrame = true;
			break;

		case KEY_SIX:
			showcaseType = EVADE;
			firstFrame = true;
			break;

		default:
			break;
	} // Key switch





	switch (showcaseType)
	{
		case SEEK:
			CaseSeek(database, deltaTime);
			break;

		case FLEE:
			CaseFlee(database, deltaTime);
			break;

		case ARRIVE:
			CaseArrive(database, deltaTime);
			break;

		case WANDER:
			CaseWander(database, deltaTime);
			break;

		case PURSUE:
			CasePursue(database, deltaTime);
			break;

		case EVADE:
			CaseEvade(database, deltaTime);
			break;
	} // Key showcaseType













} // Game





/////////////////////////
//
// HELP FUNCTIONS
//
/////////////////////////



void CaseSeek(Database& database, float deltaTime)
{

	DrawText("1. Seek", textPositionX * textOffsetX, textPositionY, 30, RED);

	// Reset positions
	if (firstFrame)
	{
		// Reset seeker position
		database.GetNpc(0).SetPosition(Vector2(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.8f));
		database.GetNpc(0).SetRotation(NPC_DEFAULT_ROTATION);


		// Reset target position
		float rng = (float)(GetRandomValue(10, 9990) / 10000.0f);
		database.GetNpc(1).SetPosition(Vector2(SCREEN_WIDTH * rng, SCREEN_HEIGHT * 0.1f));

		firstFrame = false;
	}

	// Drawing the target
	float targetPosX = database.GetNpc(1).GetPosition().x;
	float targetPosY = database.GetNpc(1).GetPosition().y;
	DrawCircle(targetPosX, targetPosY, 10, RED);

	KinematicSeek seek;
	seek.SetCharacter(database.GetNpc(0));
	seek.SetTarget(database.GetNpc(1));

	database.GetNpc(0).Update(seek.GetSteering(), deltaTime);

	// Reset positions when reaching target
	if (database.GetNpc(0).GetPosition().y <= database.GetNpc(1).GetPosition().y)
	{
		firstFrame = true;
	}

} // CaseSeek



void CaseFlee(Database& database, float deltaTime)
{
	DrawText("2. Flee", textPositionX * (textOffsetX + 1.0f), textPositionY, 30, RED);

	counter += deltaTime;

	// Reset positions
	if (firstFrame)
	{
		// Reset counter
		counter = 0.0f;

		// Reset main NPC position
		database.GetNpc(0).SetPosition(Vector2(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f));
		database.GetNpc(0).SetRotation(NPC_DEFAULT_ROTATION);

		firstFrame = false;
	}

	if (counter > 0.5f)
	{
		counter = 0.0f;
	}

	if (counter == 0.0f)
	{
		// Reset target position
		float rngX = (float)(GetRandomValue(2000, 8000) / 10000.0f);
		float rngY = (float)(GetRandomValue(2000, 8000) / 10000.0f);
		database.GetNpc(1).SetPosition(Vector2(SCREEN_WIDTH * rngX, SCREEN_HEIGHT * rngY));
	}


	// Drawing the target
	float targetPosX = database.GetNpc(1).GetPosition().x;
	float targetPosY = database.GetNpc(1).GetPosition().y;
	DrawCircle(targetPosX, targetPosY, 10, RED);

	KinematicFlee flee;
	flee.SetCharacter(database.GetNpc(0));
	flee.SetTarget(database.GetNpc(1));

	database.GetNpc(0).Update(flee.GetSteering(), deltaTime);

	// Reset positions
	if (database.GetNpc(0).GetPosition().x < 0.0f ||
		database.GetNpc(0).GetPosition().x > SCREEN_WIDTH ||
		database.GetNpc(0).GetPosition().y < 0.0f ||
		database.GetNpc(0).GetPosition().y > SCREEN_HEIGHT
		)
	{
		firstFrame = true;
	}


} // CaseFlee






void CaseArrive(Database& database, float deltaTime)
{


	DrawText("3. Arrive", textPositionX * (textOffsetX + 2.0f), textPositionY, 30, RED);

	// Reset positions
	if (firstFrame)
	{
		// Reset seeker position
		database.GetNpc(0).SetPosition(Vector2(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.8f));
		database.GetNpc(0).SetRotation(NPC_DEFAULT_ROTATION);


		// Reset target position
		float rng = (float)(GetRandomValue(10, 9990) / 10000.0f);
		database.GetNpc(1).SetPosition(Vector2(SCREEN_WIDTH * rng, SCREEN_HEIGHT * 0.1f));

		firstFrame = false;
	}

	// Drawing the target
	float targetPosX = database.GetNpc(1).GetPosition().x;
	float targetPosY = database.GetNpc(1).GetPosition().y;
	DrawCircle(targetPosX, targetPosY, 10, RED);

	KinematicArrive arrive;
	arrive.SetCharacter(database.GetNpc(0));
	arrive.SetTarget(database.GetNpc(1));

	database.GetNpc(0).Update(arrive.GetSteering(), deltaTime);

	// Reset positions when reaching target
	float distance = Vector2Length(Vector2Subtract(database.GetNpc(1).GetPosition(), database.GetNpc(0).GetPosition()));


	if (distance < arrive.GetStopRadius())
	{
		firstFrame = true;
	}
} // Case Arrive



void CaseWander(Database& database, float deltaTime)
{
	DrawText("4. Wander", textPositionX * (textOffsetX + 3.0f), textPositionY, 30, RED);

	// Reset positions
	if (firstFrame)
	{
		// Reset npc position
		int rng = GetRandomValue(0, 3);

		switch (rng)
		{
		case 0:
			database.GetNpc(0).SetPosition(Vector2(SCREEN_WIDTH * 0.2f, SCREEN_HEIGHT * 0.8f));
			database.GetNpc(0).SetRotation(7 * PI / 4);
			break;
		case 1:
			database.GetNpc(0).SetPosition(Vector2(SCREEN_WIDTH * 0.2f, SCREEN_HEIGHT * 0.2f));
			database.GetNpc(0).SetRotation(PI / 4);
			break;
		case 2:
			database.GetNpc(0).SetPosition(Vector2(SCREEN_WIDTH * 0.8f, SCREEN_HEIGHT * 0.2f));
			database.GetNpc(0).SetRotation(3 * PI / 4);
			break;
		case 3:
			database.GetNpc(0).SetPosition(Vector2(SCREEN_WIDTH * 0.8f, SCREEN_HEIGHT * 0.8f));
			database.GetNpc(0).SetRotation(5 * PI / 4);
			break;
		}


		firstFrame = false;
	}


	KinematicWander wander;
	wander.SetCharacter(database.GetNpc(0));
	wander.SetTarget(database.GetNpc(1));

	database.GetNpc(0).Update(wander.GetSteering(), deltaTime);

	// Reset position
	if (database.GetNpc(0).GetPosition().x < 0.0f ||
		database.GetNpc(0).GetPosition().x > SCREEN_WIDTH ||
		database.GetNpc(0).GetPosition().y < 0.0f ||
		database.GetNpc(0).GetPosition().y > SCREEN_HEIGHT
		)
	{
		firstFrame = true;
	}

} // Case Wander



void CasePursue(Database& database, float deltaTime)
{
	DrawText("5. Pursue", textPositionX * (textOffsetX + 4.0f), textPositionY, 30, RED);

	// Reset positions
	if (firstFrame)
	{
		// Reset main NPC position
		database.GetNpc(0).SetPosition(Vector2(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.8f));
		database.GetNpc(0).SetRotation(NPC_DEFAULT_ROTATION);

		// Reset target position
		database.GetNpc(1).SetPosition(Vector2(Vector2(SCREEN_WIDTH * 0.1f, SCREEN_HEIGHT * 0.1f)));

		firstFrame = false;
	}



	// Setting a position for the target to seek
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



	// Reset pursuer position
	if (database.GetNpc(0).GetPosition().y <= database.GetNpc(1).GetPosition().y)
	{
		database.GetNpc(0).SetPosition(Vector2(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.8f));
		database.GetNpc(0).SetRotation(NPC_DEFAULT_ROTATION);
	}
} // CasePursue



void CaseEvade(Database& database, float deltaTime)
{
	DrawText("6. Evade", textPositionX * (textOffsetX + 5.0f), textPositionY, 30, RED);

	if (firstFrame)
	{

		// Reset main npc position
		database.GetNpc(0).SetPosition(Vector2(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f));
		database.GetNpc(0).SetRotation(NPC_DEFAULT_ROTATION);

		// Reset chasing npc position
		int rng = GetRandomValue(0, 3);

		switch (rng)
		{
		case 0:
			database.GetNpc(1).SetPosition(Vector2(SCREEN_WIDTH * 0.2f, SCREEN_HEIGHT * 0.8f));
			database.GetNpc(1).SetRotation(7 * PI / 4);
			break;
		case 1:
			database.GetNpc(1).SetPosition(Vector2(SCREEN_WIDTH * 0.2f, SCREEN_HEIGHT * 0.2f));
			database.GetNpc(1).SetRotation(PI / 4);
			break;
		case 2:
			database.GetNpc(1).SetPosition(Vector2(SCREEN_WIDTH * 0.8f, SCREEN_HEIGHT * 0.2f));
			database.GetNpc(1).SetRotation(3 * PI / 4);
			break;
		case 3:
			database.GetNpc(1).SetPosition(Vector2(SCREEN_WIDTH * 0.8f, SCREEN_HEIGHT * 0.8f));
			database.GetNpc(1).SetRotation(5 * PI / 4);
			break;
		}


		firstFrame = false;
	}



	// Make the chasing npc chase the main npc
	KinematicArrive arriveTargetNpc;
	arriveTargetNpc.SetCharacter(database.GetNpc(1));
	arriveTargetNpc.SetTarget(database.GetNpc(0));
	database.GetNpc(1).Update(arriveTargetNpc.GetSteering(), deltaTime);

	KinematicEvade evade = KinematicEvade(database.GetNpc(0), database.GetNpc(1));

	database.GetNpc(0).Update(evade.GetSteering(), deltaTime);


	// Reset position
	if (database.GetNpc(0).GetPosition().x < 0.0f ||
		database.GetNpc(0).GetPosition().x > SCREEN_WIDTH ||
		database.GetNpc(0).GetPosition().y < 0.0f ||
		database.GetNpc(0).GetPosition().y > SCREEN_HEIGHT
		)
	{
		firstFrame = true;
	}

} // CaseEvade





/*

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

*/