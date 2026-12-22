#pragma once
#include "raylib.h"
#include "raymath.h"
#include "globals.h"
#include "kinematicSteeringOutput.h"

class Npc
{
private:
	Vector2 position = { 960, 520 };
	float rotation = 0;
	Vector2 linearVelocity{ 0, 0 };
	float angularVelocity = 2.0f;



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

	Vector2 GetFrontalVertex();



	/////////////////////////////////////
	/////////////////////////////////////
	// 
	//  OTHER METHODS
	// 
	/////////////////////////////////////
	/////////////////////////////////////



	void Update(const KinematicSteeringOutput& steering, float deltaTime);
};