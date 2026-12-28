#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include "kinematicArrive.h"
#include "kinematicSteeringOutput.h"






/////////////////////////////////////
/////////////////////////////////////
// 
//  GETTERS / SETTERS
// 
/////////////////////////////////////
/////////////////////////////////////



Npc KinematicArrive::GetCharacter()
{
	return character;
}
void KinematicArrive::SetCharacter(Npc newCharacter)
{
	character = newCharacter;
}

Npc KinematicArrive::GetTarget()
{
	return target;
}
void KinematicArrive::SetTarget(Npc newTarget)
{
	target = newTarget;
}

float KinematicArrive::GetSatisfactionRadius()
{
	return satisfactionRadius;
}

float KinematicArrive::GetStopRadius()
{
	return stopRadius;
}

float KinematicArrive::GetTimeToTarget()
{
	return timeToTarget;
}


/////////////////////////////////////
/////////////////////////////////////
// 
//  OTHER METHODS
// 
/////////////////////////////////////
/////////////////////////////////////



KinematicSteeringOutput KinematicArrive::GetSteering()
{

	KinematicSteeringOutput result;

	Vector2 characterDirection = Vector2Subtract(character.GetFrontalVertex(), character.GetPosition());
	Vector2 directionToTarget = Vector2Subtract(target.GetPosition(), character.GetPosition());


	// Rotation (should probably still rotate i think, even if in the satisfaction radius (maybe?)) 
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



	//if (Vector2Length(directionToTarget) < GetSatisfactionRadius())
	//{
	//	result.linear = { 0.0f, 0.0f };
	//	return result;
	//}

	// Linear velocity if not in radius
	characterDirection /= GetTimeToTarget();
	characterDirection *= Vector2Length(directionToTarget) / GetSatisfactionRadius();


	if (Vector2Length(characterDirection) > NPC_MAX_LINEAR_VELOCITY)
	{
		result.linear = Vector2Scale(Vector2Normalize(characterDirection), NPC_MAX_LINEAR_VELOCITY);
	}
	else
	{
		if (Vector2Length(directionToTarget) < GetStopRadius())
		{
			result.linear = { 0.0f, 0.0f };
		}
		else
		{
			result.linear = characterDirection;
		}
	}
	

	return result;
}