#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include "KinematicFlee.h"
#include "kinematicSteeringOutput.h"




/////////////////////////////////////
/////////////////////////////////////
// 
//  GETTERS / SETTERS
// 
/////////////////////////////////////
/////////////////////////////////////



Npc KinematicFlee::GetCharacter()
{
	return character;
}
void KinematicFlee::SetCharacter(Npc newCharacter)
{
	character = newCharacter;
}

Npc KinematicFlee::GetTarget()
{
	return target;
}
void KinematicFlee::SetTarget(Npc newTarget)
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



KinematicSteeringOutput KinematicFlee::GetSteering()
{

	KinematicSteeringOutput result;

	Vector2 characterDirection = Vector2Subtract(character.GetFrontalVertex(), character.GetPosition());


	// This clamps it to max linear velocity too
	result.linear = Vector2Scale(Vector2Normalize(characterDirection), NPC_MAX_FLEE_LINEAR_VELOCITY);


	// Rotation
	Vector2 directionToTarget = Vector2Subtract(character.GetPosition(), target.GetPosition());
	float desiredRotation = atan2f(directionToTarget.y, directionToTarget.x);
	float rotationDifference = desiredRotation - character.GetRotation();

	// Get smallest rotation
	while (rotationDifference > PI)
	{
		rotationDifference -= 2.0f * PI;
	}
	while (rotationDifference < -PI)
	{
		rotationDifference += 2.0f * PI;
	}


	result.angular = Clamp(rotationDifference * NPC_ANGULAR_VELOCITY_MULTIPLIER, -NPC_MAX_ANGULAR_VELOCITY, NPC_MAX_ANGULAR_VELOCITY);

	return result;
}