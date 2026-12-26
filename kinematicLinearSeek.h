#pragma once
#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include "kinematicSteeringOutput.h"



class KinematicLinearSeek
{
	Npc& character;
	Npc& target;

public:

	KinematicLinearSeek(Npc& character, Npc& target);



	/////////////////////////////////////
	/////////////////////////////////////
	// 
	//  GETTERS / SETTERS
	// 
	/////////////////////////////////////
	/////////////////////////////////////



	Npc GetCharacter();
	void SetCharacter(Npc& newCharacter);

	Npc GetTarget();
	void SetTarget(Npc& newTarget);




	/////////////////////////////////////
	/////////////////////////////////////
	// 
	//  OTHER METHODS
	// 
	/////////////////////////////////////
	/////////////////////////////////////





	KinematicSteeringOutput GetSteering();




};

