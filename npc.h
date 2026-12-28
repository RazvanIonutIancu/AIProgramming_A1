#pragma once
#include "raylib.h"
#include "raymath.h"
#include "globals.h"
#include "kinematicSteeringOutput.h"

class Npc
{
private:
	Vector2 position = { SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.8f };
	float rotation = NPC_DEFAULT_ROTATION;
	Vector2 linearVelocity{ 0, 0 };
	float angularVelocity = 0.0f;

	bool isFleeing = false;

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

	Vector2 GetFrontalVector();

	bool GetIsFleeing();
	void SetIsFleeing(bool newBool);


	/////////////////////////////////////
	/////////////////////////////////////
	// 
	//  OTHER METHODS
	// 
	/////////////////////////////////////
	/////////////////////////////////////



	void Update(const KinematicSteeringOutput& steering, float deltaTime);
};