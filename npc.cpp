#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include <cmath>
#include "kinematicSteeringOutput.h"




/////////////////////////////////////
/////////////////////////////////////
// 
//  NPC GETTERS / SETTERS
// 
/////////////////////////////////////
/////////////////////////////////////


Vector2 Npc::GetPosition() const
{
	return position;
}

void Npc::SetPosition(Vector2 newPosition)
{
	position = newPosition;
}



float Npc::GetRotation() const
{
	return rotation;
}

void Npc::SetRotation(float newRotation)
{
	rotation = newRotation;
}



Vector2 Npc::GetLinearVelocity() const
{
	return linearVelocity;
}

void Npc::SetLinearVelocity(Vector2 newVelocity)
{
	linearVelocity = newVelocity;
		
		
		//(Vector2Length(newVelocity) <= NPC_MAX_LINEAR_VELOCITY) ? newVelocity : Vector2Scale(Vector2Normalize(newVelocity), NPC_MAX_LINEAR_VELOCITY);
}



float Npc::GetAngularVelocity() const
{
	return angularVelocity;
}

void Npc::SetAngularVelocity(float newSpeed)
{
	angularVelocity = newSpeed;
}

Vector2 Npc::GetFrontalVertex()
{
	return { position.x + cosf(rotation) * 50, position.y + sinf(rotation) * 50 };
}

Vector2 Npc::GetFrontalVector()
{
	Vector2 frontVector = { cosf(rotation), sinf(rotation) };

	return Vector2Normalize(frontVector);
}


bool Npc::GetIsFleeing()
{
	return isFleeing;
}
void Npc::SetIsFleeing(bool newBool)
{
	isFleeing = newBool;
}

/////////////////////////////////////
/////////////////////////////////////
// 
//  OTHER METHODS
// 
/////////////////////////////////////
/////////////////////////////////////

void Npc::Update(const KinematicSteeringOutput& steering, float deltaTime)
{
	SetPosition(GetPosition() + GetLinearVelocity() * deltaTime);
	SetRotation(GetRotation() + GetAngularVelocity() * deltaTime);
	
	// Easy but manual is more fun
	//Vector2 newVelocity = Vector2MoveTowards(GetLinearVelocity(), steering.linear, NPC_LINEAR_ACCELERATION * deltaTime);
	//SetLinearVelocity(newVelocity);
	
	// This


	//if (Vector2Length(steering.linear) > Vector2Length(GetLinearVelocity()) + NPC_LINEAR_ACCELERATION * deltaTime)
	//{
	//	Vector2 direction = Vector2Normalize(Vector2Subtract(steering.linear, GetLinearVelocity()));
	//	SetLinearVelocity(Vector2Add(GetLinearVelocity(), Vector2Scale(direction, NPC_LINEAR_ACCELERATION * deltaTime)));
	//}
	//else
	//{
	SetLinearVelocity(steering.linear);
	//}

	SetAngularVelocity(steering.angular);

	//Vector2 v1 = GetFrontalVertex();
	Vector2 v2 = { position.x + cosf(rotation - 2.5) * 50, position.y + sinf(rotation - 2.5) * 50 };
	Vector2 v3 = { position.x + cosf(rotation + 2.5) * 50, position.y + sinf(rotation + 2.5) * 50 };

	DrawTriangle(GetFrontalVertex(), v2, v3, BLACK);

}
