#include "MCTS_Reasoner.h"
#include <iostream>
#include <random>

void MCTS_Reasoner::ApplyAction(int slot, int player) {
	gameState.SetAndApplyAction({slot, player});
}
bool MCTS_Reasoner::Init(int id)
{
	personalID = id;
	return true;
}

int MCTS_Reasoner::Think()
{

	// create a new MCTS C4_Node which will be used to create the tree
	rootNode = new C4_Node();

	//set the active player and the current main game state
	rootNode->setActivePlayer(gameState.gameAction.playerToMove); 
	rootNode->setGameState(gameState);


	// var to track the number of iterations
	int runCount = 0;

	std::random_device rand;
	std::mt19937 mt(rand());
	// Apply the MCTS algorithm to determine the AI's move
	// - will run for maximum of MAX_RUNS iterations
	do {

		// Select - choose a node that will be expanded
		C4_Node* selectedNode = rootNode->Select();

		// Expand - expand the tree from this node
		C4_Node* expandedNode = selectedNode->Expand();

		// expandedNode will be NULL if it's a leaf node and simulation is not possible
		if (!expandedNode == NULL)
		{
			// Simulate - Simulate to an end point, starting with aiMarker turn. 	
			expandedNode->Simulate(aiMarker, mt);

			// CalcResult will trigger the back propagation of the result to the root node
			expandedNode->CalcResult();
		}

		runCount++;

	} while (runCount < maxRuns);



	// perform the action - find child node with highest ranking
	C4_Node* highestChild = rootNode->FindHighestRankingChild();
	if (!highestChild) { 
		delete rootNode;
		return -101;
		}
	int bestAction = highestChild->getGameState().gameAction.slot;

	// only a single option - make a move
	//selectedOption = options[0].get();

	//track data for output
	std::vector<int>   availableMoves = gameState.GetPossibleMoves();

	std::vector <int> nodeVisits;
	std::vector <int> nodeWins;
	std::vector <int> nodeActions;

	for (int i = 0; i < rootNode->getBranches().size(); i++)
	{

		nodeWins.push_back(rootNode->getBranches()[i]->getWins());
		nodeVisits.push_back(rootNode->getBranches()[i]->getVisits());

		nodeActions.push_back(rootNode->getBranches()[i]->getGameState().gameAction.slot);
		
	}

	//update data for output
	AInodeActions = nodeActions;
	AInodeVisits = nodeVisits;
	AInodeWins = nodeWins;
	
	delete rootNode;

	return bestAction;
}
