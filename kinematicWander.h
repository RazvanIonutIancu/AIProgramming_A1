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

	float maxRotation = 0.35f;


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

	float GetMaxRotation();


	/////////////////////////////////////
	/////////////////////////////////////
	// 
	//  OTHER METHODS
	// 
	/////////////////////////////////////
	/////////////////////////////////////





	KinematicSteeringOutput GetSteering();




};

