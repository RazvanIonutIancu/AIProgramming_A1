#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include "kinematicSeek.h"
#include "kinematicSteeringOutput.h"




/////////////////////////////////////
/////////////////////////////////////
// 
//  GETTERS / SETTERS
// 
/////////////////////////////////////
/////////////////////////////////////



Npc KinematicSeek::GetCharacter()
{
	return character;
}
void KinematicSeek::SetCharacter(Npc newCharacter)
{
	character = newCharacter;
}

Npc KinematicSeek::GetTarget()
{
	return target;
}
void KinematicSeek::SetTarget(Npc newTarget)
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



KinematicSteeringOutput KinematicSeek::GetSteering()
{

	KinematicSteeringOutput result;

	Vector2 direction = Vector2Subtract(target.GetPosition(), character.GetPosition());

	// This clamps it to max linear velocity too
	result.linear = Vector2Scale(Vector2Normalize(direction), NPC_MAX_LINEAR_VELOCITY);


	// Rotation
	float desiredRotation = atan2f(direction.y, direction.x);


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


	result.angular = Clamp(rotationDifference, -NPC_MAX_ANGULAR_VELOCITY, NPC_MAX_ANGULAR_VELOCITY);

	return result;
}