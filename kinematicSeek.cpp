#include "npc.h";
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

	result.linear = target.GetPosition();
	Vector2Normalize(result.linear);
	result.linear *= NPC_MAX_LINEAR_VELOCITY;

	Vector2 dPosition = target.GetPosition() - character.GetPosition();
	result.angular = atan2f(dPosition.y, dPosition.x);

	return result;
}