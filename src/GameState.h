#pragma once
#include <vector>
class GameState
{
public:
	GameState();

	struct GameAction {
		int slot;
		int playerToMove;   
	};

	void SetAndApplyAction(GameAction newAction);

	int SimulationWinCheck(const int board[6][7], int slot);
	std::vector<int> GetPossibleMoves();

	//shared variables
	int gameBoard[6][7];
	GameAction gameAction;
};

