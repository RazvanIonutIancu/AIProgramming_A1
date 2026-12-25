#pragma once
#pragma once
#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include "kinematicSteeringOutput.h"





class KinematicWander
{
	Npc character;
	Npc target;

	float wanderOffset = 500.0f;
	float wanderRadius = 500.0f;
	float wanderRate = 1.5f;
	float wanderOrientation = 0.0f;
	float maxAcceleration = NPC_LINEAR_ACCELERATION * 0.2f;



public:


	/////////////////////////////////////
	/////////////////////////////////////
	// 
	//  GETTERS / SETTERS
	// 
	/////////////////////////////////////
	/////////////////////////////////////



	Npc GetCharacter();
	void SetCharacter(Npc newCharacter);

	Npc GetTarget();
	void SetTarget(Npc newTarget);

	float GetWanderOffset();
	float GetWanderRadius();
	float GetWanderRate();
	float GetWanderOrientation();
	float GetMaxAcceleration();

	void SetWanderOffset(float newValue);
	void SetWanderRadius(float newValue);
	void SetWanderRate(float newValue);
	void SetWanderOrientation(float newValue);
	void SetMaxAcceleration(float newValue);


	/////////////////////////////////////
	/////////////////////////////////////
	// 
	//  OTHER METHODS
	// 
	/////////////////////////////////////
	/////////////////////////////////////



	float GetRandomBinomial();


	KinematicSteeringOutput GetSteering();



};

