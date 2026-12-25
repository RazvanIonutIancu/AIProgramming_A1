#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include "kinematicWander.h"
#include "kinematicSteeringOutput.h"






/////////////////////////////////////
/////////////////////////////////////
// 
//  GETTERS / SETTERS
// 
/////////////////////////////////////
/////////////////////////////////////



Npc KinematicWander::GetCharacter()
{
	return character;
}
void KinematicWander::SetCharacter(Npc newCharacter)
{
	character = newCharacter;
}

Npc KinematicWander::GetTarget()
{
	return target;
}
void KinematicWander::SetTarget(Npc newTarget)
{
	target = newTarget;
}


float KinematicWander::GetMaxRotation()
{
	return maxRotation;
}


/////////////////////////////////////
/////////////////////////////////////
// 
//  OTHER METHODS
// 
/////////////////////////////////////
/////////////////////////////////////



KinematicSteeringOutput KinematicWander::GetSteering()
{

	KinematicSteeringOutput result;

	Vector2 characterDirection = Vector2Subtract(character.GetFrontalVertex(), character.GetPosition());
	Vector2 directionToTarget = Vector2Subtract(target.GetPosition(), character.GetPosition());


	// This clamps it to max linear velocity too
	result.linear = Vector2Scale(Vector2Normalize(characterDirection), NPC_MAX_LINEAR_VELOCITY);


	// Rotation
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