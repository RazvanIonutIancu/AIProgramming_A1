#pragma once
#include "raylib.h"
#include "raymath.h"
#include "globals.h"
#include "kinematicSteeringOutput.h"

class Npc
{
private:
	Vector2 position;
	float rotation;
	Vector2 linearVelocity;
	float angularVelocity = NPC_MAX_ANGULAR_VELOCITY;



public:


	/////////////////////////////////////
	/////////////////////////////////////
	// 
	//  GETTERS / SETTERS
	// 
	/////////////////////////////////////
	/////////////////////////////////////



	Vector2 GetPosition() const;
	void SetPosition(Vector2 newPosition);

	float GetRotation() const;
	void SetRotation(float newRotation);

	Vector2 GetLinearVelocity() const;
	void SetLinearVelocity(Vector2 newVelocity);

	float GetAngularVelocity() const;
	void SetAngularVelocity(float newSpeed);




	/////////////////////////////////////
	/////////////////////////////////////
	// 
	//  OTHER METHODS
	// 
	/////////////////////////////////////
	/////////////////////////////////////



	void Update(const KinematicSteeringOutput& steering, float deltaTime);
};