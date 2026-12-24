#pragma once
#include "npc.h"
#include "raylib.h"
#include "raymath.h"
#include "kinematicSteeringOutput.h"
#include "iKinematicTest.h"



class KinematicSeek : public IKinematicTest
{
	Npc character;
	Npc target;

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




	/////////////////////////////////////
	/////////////////////////////////////
	// 
	//  OTHER METHODS
	// 
	/////////////////////////////////////
	/////////////////////////////////////





	KinematicSteeringOutput GetSteering();




};

