#pragma once
#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include "kinematicSteeringOutput.h"
#include "iKinematicTest.h"





class KinematicArrive : public IKinematicTest
{
	Npc character;
	Npc target;

	float maxSpeed = NPC_MAX_ANGULAR_VELOCITY;
	float satisfactionRadius = 100.0f;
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

