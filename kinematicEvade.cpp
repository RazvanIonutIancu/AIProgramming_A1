#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include "kinematicEvade.h"
#include "kinematicSteeringOutput.h"
#include "kinematicFlee.h"




KinematicEvade::KinematicEvade(Npc& character, Npc& target) : character(character), target(target)
{
}


/////////////////////////////////////
/////////////////////////////////////
// 
//  GETTERS / SETTERS
// 
/////////////////////////////////////
/////////////////////////////////////



Npc KinematicEvade::GetCharacter()
{
	return character;
}
void KinematicEvade::SetCharacter(Npc newCharacter)
{
	character = newCharacter;
}

Npc KinematicEvade::GetTarget()
{
	return target;
}
void KinematicEvade::SetTarget(Npc newTarget)
{
	target = newTarget;
}


float KinematicEvade::GetFleeRadius()
{
	return fleeRadius;
}
void KinematicEvade::SetFleeRadius(float newAmount)
{
	fleeRadius = newAmount;
}

float KinematicEvade::GetSafeRadius()
{
	return safeRadius;
}
void KinematicEvade::SetSafeRadius(float newAmount)
{
	safeRadius = newAmount;
}


/////////////////////////////////////
/////////////////////////////////////
// 
//  OTHER METHODS
// 
/////////////////////////////////////
/////////////////////////////////////



KinematicSteeringOutput KinematicEvade::GetSteering()
{


	Vector2 direction = target.GetPosition() - character.GetPosition();
	float distance = Vector2Length(direction);

	if (distance < fleeRadius)
	{
		character.SetIsFleeing(true);
	}
	else if (distance > safeRadius)
	{
		character.SetIsFleeing(false);
	}



	if (!character.GetIsFleeing())
	{
		KinematicSteeringOutput stop;
		stop.linear = Vector2Zero();
		stop.angular = 0.0f;
		return stop;
	}






	float prediction = 0.0f;

	float speed = Vector2Length(character.GetLinearVelocity());

	if (speed <= distance / maxPrediction)
	{
		prediction = maxPrediction;
	}
	else
	{
		prediction = distance / speed;
	}

	KinematicFlee flee;
	flee.SetCharacter(character);

	Npc targetPos;
	targetPos.SetPosition(Vector2Add(target.GetPosition(), Vector2Scale(target.GetLinearVelocity(), prediction)));
	flee.SetTarget(targetPos);






	return flee.GetSteering();
}