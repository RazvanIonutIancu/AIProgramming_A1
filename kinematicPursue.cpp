#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include "kinematicPursue.h"
#include "kinematicSteeringOutput.h"
#include "kinematicSeek.h"




/////////////////////////////////////
/////////////////////////////////////
// 
//  GETTERS / SETTERS
// 
/////////////////////////////////////
/////////////////////////////////////



Npc KinematicPursue::GetCharacter()
{
	return character;
}
void KinematicPursue::SetCharacter(Npc newCharacter)
{
	character = newCharacter;
}

Npc KinematicPursue::GetTarget()
{
	return target;
}
void KinematicPursue::SetTarget(Npc newTarget)
{
	target = newTarget;
}



/////////////////////////////////////
/////////////////////////////////////
// 
//  OTHER METHODS
// 
/////////////////////////////////////
/////////////////////////////////////



KinematicSteeringOutput KinematicPursue::GetSteering()
{

	float maxPrediction = 1.0f;
	float prediction = 0.0f;

	Vector2 direction = target.GetPosition() - character.GetPosition();
	float distance = Vector2Length(direction);


	float speed = Vector2Length(character.GetLinearVelocity());

	if (speed <= distance / maxPrediction)
	{
		prediction = maxPrediction;
	}
	else
	{
		prediction = distance / speed;
	}

	KinematicSeek seek;
	seek.SetCharacter(character);
	seek.SetTarget(target);
	seek.GetTarget().SetPosition(Vector2Add(seek.GetTarget().GetPosition(), Vector2Scale(seek.GetTarget().GetLinearVelocity(), prediction)));



	return seek.GetSteering();
}