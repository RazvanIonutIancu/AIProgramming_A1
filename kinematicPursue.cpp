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

	Npc targetPos;
	targetPos.SetPosition(Vector2Add(target.GetPosition(), Vector2Scale(target.GetLinearVelocity(), prediction)));
	seek.SetTarget(targetPos);

	TraceLog(LOG_INFO, "Target X: %f", target.GetPosition().x);
	TraceLog(LOG_INFO, "Target velocity X: %f", target.GetLinearVelocity().x);
	TraceLog(LOG_INFO, "Prediction: %f", prediction);

	TraceLog(LOG_INFO, "Predicted X: %f",
		target.GetPosition().x + target.GetLinearVelocity().x * prediction);

	return seek.GetSteering();
}