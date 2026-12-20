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
	linearVelocity = (Vector2Length(newVelocity) <= NPC_MAX_LINEAR_VELOCITY) ? newVelocity : Vector2Scale(Vector2Normalize(newVelocity), NPC_MAX_LINEAR_VELOCITY);
}



float Npc::GetAngularVelocity() const
{
	return angularVelocity;
}

void Npc::SetAngularVelocity(float newSpeed)
{
	angularVelocity = Clamp(newSpeed, -NPC_MAX_ANGULAR_VELOCITY, NPC_MAX_ANGULAR_VELOCITY);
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

	SetLinearVelocity(steering.linear);
	SetAngularVelocity(steering.angular);

	Vector2 v1 = { position.x + cosf(rotation) * 50, position.y + sinf(rotation) * 50 };
	Vector2 v2 = { position.x + cosf(rotation - 2.5) * 50, position.y + sinf(rotation - 2.5) * 50 };
	Vector2 v3 = { position.x + cosf(rotation + 2.5) * 50, position.y + sinf(rotation + 2.5) * 50 };

	DrawTriangle(v1, v2, v3, BLACK);

}
