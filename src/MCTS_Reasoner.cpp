#include "MCTS_Reasoner.h"
#include <iostream>
#include <random>

void MCTS_Reasoner::ApplyAction(int slot, int player) {
	gameState.SetAndApplyAction({slot, player});
}
bool MCTS_Reasoner::Init(int id, int maxRuns, float expParameter, bool UCTByWinRate)
{
	personalID = id;
	maxRuns = maxRuns;

	return true;
}
int MCTS_Reasoner::Think()
{
	rootNode = new C4_Node();

	rootNode->setActivePlayer(2);//player starts 
	rootNode->setGameState(gameState);

	int runCount = 0;

	std::random_device rand;
	std::mt19937 mt(rand());
	//Main MCTS algorithm
	do {
		C4_Node* selectedNode = rootNode->Select(expParameter);
		C4_Node* expandedNode = selectedNode->Expand(mt);
		expandedNode->Simulate(mt);
		// CalcResult will trigger the back propagation of the result to the root node
		expandedNode->CalcResult();

		runCount++;

	} while (runCount < maxRuns);

	C4_Node* highestChild = rootNode->FindHighestRankingChild(UCTByWinRate);
	if (!highestChild) { 
		delete rootNode;
		return -101;
		}
	int bestAction = highestChild->getGameState().gameAction.slot;
	
	delete rootNode;
	return bestAction;
}