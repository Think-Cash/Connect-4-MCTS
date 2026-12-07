#include "C4_Node.h"

int getOppositeMove(int currentMove) {
	if (currentMove == 1) return 2;
	else if (currentMove == 2) return 1;
	else return 0;
}

C4_Node::C4_Node()
{
	isEndState = false;
	parent = nullptr;
	wins = 0;
	visits = 0;
	activePlayer = 0;
	simulationWinner = 0;

}
C4_Node::C4_Node()
{
	// parent will be deleted by its parent so we don't need to clean it up here
	parent = nullptr;

	for (auto branch : branches)
	{
		delete branch;
	}
	branches.clear();
	availableMoves.clear();
}
/*
* Select - will perform the Select step of the MCTS algorithm
*  will select down a path according to the selection policy until leaf is found
*/
C4_Node* C4_Node::Select()
{
	if (availableMoves.size() > 0)
	{
		// still unexplored branches, explore
		return this;
	}

	if (isEndState )
	{
		// leaf node, return and will be handled by Reasoner
		return this;
	}


	// TASK TODO - replace below below code with UCT based selection
	//  - remember to call 'Select()' on the node 
	constexpr float explorationParameter = 1;
	std::pair<float, int> highestUCT = std::pair(0.f, -1);

	for (int i = 0; i < branches.size(); i++) {
		float UCT = branches[i]->getWins() / branches[i]->getVisits() + (explorationParameter * sqrt(log(getVisits() / branches[i]->getVisits())));
		if (UCT > highestUCT.first)
			highestUCT = std::pair(UCT, i);
	}

	return branches[highestUCT.second]->Select();
}
/*
* Expand  - will perform the Expansion step of the MCTS algorithm
* will add a new node by randomly selecting from all possible moves
*/
C4_Node* C4_Node::Expand()
{

	if (isEndState)
	{
		//std::cout << "Cannont expand - leaf " << std::endl;
		return NULL; // if this is game end state, we cannot expand
	}
	else
	{
		// pick a random move from, the unexplored ones
		int randomMove = rand() % availableMoves.size();
		std::pair<int, int> move = availableMoves[randomMove];

		// delete the selected move from vector
		availableMoves.erase(availableMoves.begin() + randomMove);

		// create a new child node 
		C4_Node* childNode = new C4_Node();
		childNode->setParent(this);

		// flip the marker to other player
		int nextTurn = getOppositeMove(activePlayer);
		childNode->setActivePlayer(nextTurn);

		// create the new world state
		GameState newWorldState;
		newWorldState.gameBoard = this->worldState.gameBoard;
		GameAction newAction(move.first, move.second, nextTurn);

		// apply the move to the board and set the child's state
		newWorldState.SetAndApplyAction(newAction);
		childNode->setGameState(newWorldState);

		// add the newly created node as a child of current node		
		branches.push_back(childNode);

		// reutrn node, for simulation
		return childNode;
	}
}