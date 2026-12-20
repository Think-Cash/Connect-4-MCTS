#pragma once
#include "C4_Node.h"
#include "GameState.h"

class MCTS_Reasoner {

private:
	C4_Node* rootNode;
 
	//All default values should be overridden by the Init function
	int maxRuns = 10000;
	float expParameter = 1.4f;
	bool UCTByWinRate = false;
	int personalID = -1;

	GameState gameState;

	//for reference
	const int aiMarker = 1;
	const int playerMarker = 2;

public:
	int Think();
	bool Init(int id, int maxRuns, float expParameter, bool UCTByWinRate);
	void ApplyAction(int slot, int player);//middle man between main class and game state
};

