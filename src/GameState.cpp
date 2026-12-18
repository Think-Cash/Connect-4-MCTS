#include "GameState.h"
#include <godot_cpp/core/print_string.hpp>
GameState::GameState()
{
	std::memset(gameBoard, 0, sizeof(gameBoard));//fill board with 0 for no space taken up
}

void GameState::SetAndApplyAction(GameAction newAction)
{
	gameAction = newAction;
	for (int i = 0; i <= 5; i++) {
		if (gameBoard[i][newAction.slot] == 0) {
			gameBoard[i][newAction.slot] = newAction.playerToMove;
			return;
		}
	}
	godot::print_line("ERROR - invalid action applied GameState.cpp SetAndApplyAction()");
}
	

/**
* setAndApplyAction will return all possible moves from the stored board state
*/
std::vector<int> GameState::GetPossibleMoves()
{
	std::vector<int> possibleMoves;
	for (int i = 6; i >= 0; i--) {
		if (gameBoard[5][i] == 0)
			possibleMoves.push_back(i);
	}
	return possibleMoves;
}

int GameState::SimulationWinCheck(const int board[6][7], int slot) {//check if a winning move was made
	struct int2 {
		int x;
		int y;
	};
	//Find where the piece landed
	int player;// 1 for AI 2 for Player
	int2 piecePosition = {-1,-1};//row, column
	const int* current_row = nullptr;// best method I found for copying a full array to another variable
	int current_space;

	for (int i = 5; i >= 0; i--) {
		current_row = board[i];
		current_space = current_row[slot];
		if (current_space != 0) {
			player = int(current_space);
			piecePosition = {i, slot};
			break;
		}
		else  if (i == 0){
			//godot::print_line("ERROR no free space found in GD::Example::WinCheck for slot " + godot::String::num_int64(slot));
			return 0;
		}
	}
	//Check if horizontal win
	int check_slot;
	int left_matches = 0;
	int right_matches = 0;
	for (int i = 1; i < 4; i++) {
		if (slot + i > 6) {
			right_matches = i - 1;
			break;
		}
		check_slot = current_row[slot + i];
		if (int(check_slot) != player) {
			right_matches = i - 1;//there isn't 4 pieces to the right but we'll add them in case there are more to the left. -1 because the for loop starts at 1
			break;
		}
		else if (i == 3) {
			return true;//if it counts 3 ahead and determines all 4 in a row are this player's colour, it's a win
		}
	}
	for (int i = 1; i < 4; i++) {
		if (slot - i < 0) {
			left_matches = i - 1;
			break;
		}
		check_slot = current_row[slot - i];
		if (int(check_slot) != player) {
			left_matches = i - 1;
			break;
		}
		else if (i == 3) {
			return true;
		}
	}
	if (left_matches + right_matches >= 3) {
		return true;
	}
	
	//Check for vertical wins
	int verticalCount = 0;
	for (int i = 5; i >= 0; i--) {
		current_row = board[i];
		check_slot = current_row[slot];
		if (int(check_slot) != player) {
			verticalCount = 0;
		}
		else {
			verticalCount++;
		}
		if (verticalCount == 4) {
			return true;
		}
	}

	//Check for diagonal wins part 1 (bottom left to top right)
	int up_slope_count = 0;
	//North East 
	for (int i = 1; i < 6; i++) {//longest diagonal straight in connect 4 is 6 spaces so 5 discluding the player slot
		if (piecePosition.x + i > 5 || slot + i > 6) {
			up_slope_count = i - 1;
			break;
		}
		current_row = board[piecePosition.x + i];
		check_slot = current_row[slot + i];
		if (int(check_slot) != player) {
			up_slope_count = i - 1;
			break;	
		}
		else if (i == 3) {
			return true;
		}
	}
	//South West
	for (int i = 1; i < 6; i++) {//longest diagonal straight in connect 4 is 6 spaces so 5 discluding the player slot
		if (piecePosition.x - i < 0 || slot - i < 0) {
			up_slope_count += i - 1;
			break;
		}
		current_row = board[piecePosition.x - i];
		check_slot = current_row[slot - i];
		if (int(check_slot) != player) {
			up_slope_count += i - 1;
			break;	
		}
		else if (i == 3) {
			return true;
		}
	}
	if (up_slope_count >= 3) {
		return true;
	}

	//Part 2 top left to bottom right
	int down_slope_count = 0;
	//North West (200)
	for (int i = 1; i < 6; i++) {//longest diagonal straight in connect 4 is 6 spaces so 5 discluding the player slot
		if (piecePosition.x + i > 5 || slot - i < 0) {
			down_slope_count = i - 1;
			break;
		}
		current_row = board[piecePosition.x + i];
		check_slot = current_row[slot - i];
		if (int(check_slot) != player) {
			down_slope_count = i - 1;
			break;	
		}
		else if (i == 3) {
			return true;
		}
	}
	//South East
	for (int i = 1; i < 6; i++) {//longest diagonal straight in connect 4 is 6 spaces so 5 discluding the player slot
		if (piecePosition.x - i < 0 || slot + i > 6) {
			down_slope_count += i - 1;
			break;
		}
		current_row = board[piecePosition.x - i];
		check_slot = current_row[slot + i];
		if (int(check_slot) != player) {
			down_slope_count += i - 1;
			break;	
		}
		else if (i == 3) {
			return true;
		}
	}
	if (down_slope_count >= 3) {
		return true;
	}
	return 0;//if you get this far there's no more hope for the win
}