#pragma once
#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include "kinematicSteeringOutput.h"





class KinematicArrive
{
	Npc character;
	Npc target;

	float maxSpeed = NPC_MAX_LINEAR_VELOCITY;
	const float satisfactionRadius = 100.0f;
	float stopRadius = satisfactionRadius * 0.5f;
	float timeToTarget = 1.0f;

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

	float GetSatisfactionRadius();

	float GetStopRadius();

	float GetTimeToTarget();




	/////////////////////////////////////
	/////////////////////////////////////
	// 
	//  OTHER METHODS
	// 
	/////////////////////////////////////
	/////////////////////////////////////





	KinematicSteeringOutput GetSteering();




};

