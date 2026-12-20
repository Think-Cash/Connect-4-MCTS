#include "gdexample.h"
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void GDExample::_bind_methods() {

	//functions
	ClassDB::bind_method(D_METHOD("AIMove", "board"), &GDExample::AIMove);
	ClassDB::bind_method(D_METHOD("WinCheck", "board", "slot"), &GDExample::WinCheck);

	//properties
	ClassDB::bind_method(D_METHOD("set_random_bool", "p_random_bool"), &GDExample::set_random_bool);
	ClassDB::bind_method(D_METHOD("get_random_bool"), &GDExample::get_random_bool);

	ClassDB::bind_method(D_METHOD("set_UCT_type", "p_UCT_type"), &GDExample::set_UCT_type);
	ClassDB::bind_method(D_METHOD("get_UCT_type"), &GDExample::get_UCT_type);

	ClassDB::bind_method(D_METHOD("set_exploration_parameter", "p_exploration_parameter"), &GDExample::set_exploration_parameter);
	ClassDB::bind_method(D_METHOD("get_exploration_parameter"), &GDExample::get_exploration_parameter);

	ClassDB::bind_method(D_METHOD("set_max_runs", "p_max_runs"), &GDExample::set_max_runs);
	ClassDB::bind_method(D_METHOD("get_max_runs"), &GDExample::get_max_runs);

	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "randomMoves"), "set_random_bool", "get_random_bool");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "UCTByWinRate"), "set_UCT_type", "get_UCT_type");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "Exploration Parameter"), "set_exploration_parameter", "get_exploration_parameter");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "Max Runs"), "set_max_runs", "get_max_runs");
}

GDExample::GDExample() {
	
}

GDExample::~GDExample() {
}
//godot getters and setters used by the engine
void GDExample::set_random_bool(const bool p_random_bool) {
	randomMoves = p_random_bool;
}

bool GDExample::get_random_bool() const {
	return randomMoves;
}

void GDExample::set_UCT_type(const bool p_UCT_type) {
	UCTByWinRate = p_UCT_type;
}

bool GDExample::get_UCT_type() const {
	return UCTByWinRate ;
}

void GDExample::set_exploration_parameter(const float p_exploration_parameter) {
	expParameter = p_exploration_parameter;
}

float GDExample::get_exploration_parameter() const {
	return expParameter;
}

void GDExample::set_max_runs(const int p_max_runs) {
	maxRuns = p_max_runs;
}

int GDExample::get_max_runs() const {
	return maxRuns;
}

int GDExample::AIMove(Array board) {
	if (!reasonerInitiated) {
		reasoner.Init(1, maxRuns, expParameter, UCTByWinRate);
		reasonerInitiated = false;
	}
	int slot = 0;
	if (randomMoves) {
	std::random_device rand;
	std::mt19937 mt(rand());
	std::uniform_int_distribution<int> dist(0, 6);
	Array top_row;//to use a 2d array from godot in c++ you have to first break it down
	Variant top_space;//then grab it as a variant, which is a mystery box that could contain any type
	do {
		slot = dist(mt);
		top_row = board[5];
		top_space = top_row[slot];
		//print_line("top space is " + String(top_space) + " slot is " + String::num_int64(slot));
	}
	while (int(top_space) != 0);//then cast it and hope for the best
	}
	else {
		print_line("AI move active! Thinking...");
		slot = reasoner.Think();
		if (slot == -101)
			godot::print_line("ERROR no child found for highest child in MCTS_Reasoner::Think()");
	}
		
	return slot;
}

bool GDExample::WinCheck(Array board, int slot) {//check if a winning move was made
	//Find where the piece landed
	int player;// 1 for AI 2 for Player
	int2 piecePosition = {-1,-1};//row, column
	Array current_row;
	Variant current_space;

	for (int i = 5; i >= 0; i--) {
		current_row = board[i];
		current_space = current_row[slot];
		if (int(current_space) != 0) {
			player = int(current_space);
			piecePosition = {i, slot};
			print_line("piece position is " + String::num_int64(piecePosition.x) + ", " + String::num_int64(piecePosition.y));
			break;
		}
		else  if (i == 0){
			print_line("ERROR no free space found in GD::Example::WinCheck for slot " + String::num_int64(slot));
			return false;
		}
	}
	//Since move is valid, commit to board:
	reasoner.ApplyAction(slot, player);
	
	//Check if horizontal win
	Variant check_slot;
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
		print_line("Middle piece in a horizontal line");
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
			print_line("Vertical line");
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
		print_line("Upwards slope diagonal win");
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
		print_line("Downwards slope diagonal win");
		return true;
	}
	print_line("No win detected, Play continues");
	return false;//if you get this far there's no more hope for the win
}