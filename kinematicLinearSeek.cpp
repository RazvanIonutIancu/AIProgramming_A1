#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include "kinematicLinearSeek.h"
#include "kinematicSteeringOutput.h"










KinematicLinearSeek::KinematicLinearSeek(Npc& character, Npc& target) : character(character), target(target)
{}


/////////////////////////////////////
/////////////////////////////////////
// 
//  GETTERS / SETTERS
// 
/////////////////////////////////////
/////////////////////////////////////



Npc KinematicLinearSeek::GetCharacter()
{
	return character;
}
void KinematicLinearSeek::SetCharacter(Npc& newCharacter)
{
	character = newCharacter;
}

Npc KinematicLinearSeek::GetTarget()
{
	return target;
}
void KinematicLinearSeek::SetTarget(Npc& newTarget)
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



KinematicSteeringOutput KinematicLinearSeek::GetSteering()
{

	KinematicSteeringOutput result;

	Vector2 characterDirection = Vector2Subtract(character.GetFrontalVertex(), character.GetPosition());
	Vector2 directionToTarget = Vector2Subtract(target.GetPosition(), character.GetPosition());


	// This clamps it to max linear velocity too
	result.linear = Vector2Scale(Vector2Normalize(characterDirection), NPC_MAX_LINEAR_VELOCITY);


	// Rotation
	//float desiredRotation = atan2f(directionToTarget.y, directionToTarget.x);

	character.SetRotation(atan2f(directionToTarget.y, directionToTarget.x));


	result.angular = 0.0f;

	return result;
}