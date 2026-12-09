#include "C4_Node.h"
#include <cstring>
#include <cmath>
#include <limits>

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
C4_Node::~C4_Node()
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

	constexpr float explorationParameter = 1;
	std::pair<float, int> highestUCT = {-std::numeric_limits<float>::infinity(), 0};//UCT value, Branch Index

	for (int i = 0; i < branches.size(); i++) {
		if (branches[i]->visits == 0) {//a branch with 0 visits is said to have infinite UCT
			return branches[i]->Select();
		}
		float UCT = float(branches[i]->getWins()) / float(branches[i]->getVisits()) + (explorationParameter * sqrt(log(float(getVisits()) / float(branches[i]->getVisits()))));
		if (UCT > highestUCT.first)
			highestUCT = {UCT, i};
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
		int move = availableMoves[randomMove];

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
		std::memcpy(newWorldState.gameBoard, this->worldState.gameBoard, sizeof(newWorldState.gameBoard));//would it kill c++ to let me assign an array to another array? could it not just do this under the hood? a bit of syntactic sugar?
		GameState::GameAction newAction{move, nextTurn};

		// apply the move to the board and set the child's state
		newWorldState.SetAndApplyAction(newAction);
		childNode->setGameState(newWorldState);

		// add the newly created node as a child of current node		
		branches.push_back(childNode);

		// reutrn node, for simulation
		return childNode;
	}
}
#/*
* Simulate  - will perform the Simulate step of the MCTS algorithm
* will play random moves until a end state is found, and set the simulationWinner
*/
void C4_Node::Simulate(int startingTurn, std::mt19937& mt)
{
	GameState stateCopy = getGameState();
	setActivePlayer(startingTurn);
	int currentWinner = 0;

	while (currentWinner == 0) {
		std::vector<int> hypotheticalMoves = stateCopy.GetPossibleMoves();
		if (hypotheticalMoves.empty()) {
			simulationWinner = 0;
			return;
		}
		else {
			std::uniform_int_distribution<int> dist{0, int(hypotheticalMoves.size() - 1)};
			int randomMove = dist(mt);
			GameState::GameAction courseOfAction;
			courseOfAction.slot = hypotheticalMoves[randomMove];
			courseOfAction.playerToMove = activePlayer;

			hypotheticalMoves.clear();

			currentWinner = stateCopy.SimulationWinCheck(stateCopy.gameBoard, courseOfAction.slot);
			if (currentWinner != 0) {
				simulationWinner = currentWinner;
				stateCopy.SetAndApplyAction(courseOfAction);//Should only be done after checking for a win, as checking a win already assumes a coin is being inserted. 
				return;
			}
			else
				stateCopy.SetAndApplyAction(courseOfAction);
				activePlayer = getOppositeMove(activePlayer);
		}
	}

}



/*
* CalcResult will determing if the AI won or lost, and trigger the back propagation
*/

void C4_Node::CalcResult()
{

	int aiMarker = 1;

	if (simulationWinner == aiMarker)
	{
		Backpropagate(1);
	}
	else if (simulationWinner == 0)
	{
		Backpropagate(0);
	}
	else
	{
		Backpropagate(-1);
	}
}



/*
* Backpropagate  - will perform the Backpropagate step of the MCTS algorithm
* the result will be returned back up the tree branches to the root node
*/

void C4_Node::Backpropagate(int result)
{
	visits++;
	if (result == 1 || 0)
		wins++;
	if (parent)
		parent->Backpropagate(result);


}




// status tracking and updates



/**
*  setGameState will set the game state for the node, as well as calling generatePossibleMoves to update status
*/

void C4_Node::setGameState(GameState newWorldState)
{
	worldState = newWorldState;
	generatePossibleMoves();
}


/**
*  generatePossibleMoves will calculate the possible moves from this node and set the isEndState variable appropriately
*  should only be called once when node's game state is defined
*/
void C4_Node::generatePossibleMoves()
{

	availableMoves = worldState.GetPossibleMoves();

	if (availableMoves.size() == 0)
		isEndState = true;

	//if (worldState.CheckWin() != int::NONE)
	//	isEndState = true;
}





/*
* FindHighestRankingChild will determine which of this node's children has the highest metric
*/

C4_Node* C4_Node::FindHighestRankingChild()
{

	if (branches.size() == 0)
		return NULL;

	float maxWins = 0;
	int maxIndex = 0;

	for (int i = 0; i < branches.size(); i++)
	{

		float nodeWinRate = ((float)branches[i]->getWins()) / branches[i]->getVisits();

		if (nodeWinRate > maxWins)
		{
			maxIndex = i;
			maxWins = nodeWinRate;
		}
	}

	return branches[maxIndex];
}

#/*
* resetNode will return the node to its default values
*/

void C4_Node::resetNode()
{
	branches.clear();
	wins = 0;
	visits = 0;
	availableMoves.clear();
}