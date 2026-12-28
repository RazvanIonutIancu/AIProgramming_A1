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







float KinematicWander::GetWanderOffset()
{
	return wanderOffset;
}

float KinematicWander::GetWanderRadius()
{
	return wanderRadius;
}

float KinematicWander::GetWanderRate()
{
	return wanderRate;
}

float KinematicWander::GetWanderOrientation()
{
	return wanderOrientation;
}

float KinematicWander::GetMaxAcceleration()
{
	return maxAcceleration;
}





void KinematicWander::SetWanderOffset(float newValue)
{
	wanderOffset = newValue;
}

void KinematicWander::SetWanderRadius(float newValue)
{
	wanderRadius = newValue;
}

void KinematicWander::SetWanderRate(float newValue)
{
	wanderRate = newValue;
}

void KinematicWander::SetWanderOrientation(float newValue)
{
	wanderOrientation = newValue;
}

void KinematicWander::SetMaxAcceleration(float newValue)
{
	maxAcceleration = newValue;
}


/////////////////////////////////////
/////////////////////////////////////
// 
//  OTHER METHODS
// 
/////////////////////////////////////
/////////////////////////////////////


// Generates random value between -1 and 1, leans towards 0
float KinematicWander::GetRandomBinomial()
{
	float first = (float)GetRandomValue(0, 100) / 100.0f;
	float second = (float)GetRandomValue(0, 100) / 100.0f;
	return first - second;
}






KinematicSteeringOutput KinematicWander::GetSteering()
{

	KinematicSteeringOutput result;

	// Update wander orientation
	SetWanderOrientation(GetWanderOrientation() + GetRandomBinomial() * GetWanderRate());

	// Calculate the combined target orientation
	float targetOrientation = GetWanderOrientation() + character.GetRotation();

	// Calculate the center of the wander circle
	Vector2 targetPosition = character.GetPosition() + Vector2Scale(character.GetFrontalVector(), GetWanderOffset());

	// Calculate the target location
	Vector2 orientationVector = { cosf(targetOrientation), sinf(targetOrientation) };
	targetPosition += GetWanderRadius() * orientationVector;

	target.SetPosition(targetPosition);

	Vector2 targetDirection = Vector2Subtract(target.GetPosition(), character.GetPosition());

	// Rotation
	float desiredRotation = atan2f(targetDirection.y, targetDirection.x);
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

	result.angular = rotationDifference;

	result.linear = Vector2Scale(character.GetFrontalVector(), GetMaxAcceleration());
	

	// DEBUG draw
	Vector2 circleCenter = character.GetPosition() + Vector2Scale(character.GetFrontalVector(), wanderOffset);
	DrawCircleLines(circleCenter.x, circleCenter.y, wanderRadius, BLUE);
	DrawCircle(targetPosition.x, targetPosition.y, 10, RED);



	return result;
}

