#pragma once
#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include "kinematicSteeringOutput.h"



class KinematicEvade
{
	Npc& character;
	Npc& target;

	float maxPrediction = 3.0f;

	float fleeRadius = 100.0f;
	float safeRadius = 300.0f;


public:

	KinematicEvade(Npc& character, Npc& target);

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

	bool GetIsFleeing();
	void SetIsFleeing(bool newBool);

	float GetFleeRadius();
	void SetFleeRadius(float newAmount);

	float GetSafeRadius();
	void SetSafeRadius(float newAmount);




	/////////////////////////////////////
	/////////////////////////////////////
	// 
	//  OTHER METHODS
	// 
	/////////////////////////////////////
	/////////////////////////////////////





	KinematicSteeringOutput GetSteering();




};

