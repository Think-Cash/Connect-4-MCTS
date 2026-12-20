#pragma once
#include <godot_cpp/classes/sprite2d.hpp>
#include <random>
#include "MCTS_Reasoner.h"

namespace godot {

	class GDExample : public Sprite2D {
		GDCLASS(GDExample, Sprite2D)
	
	private:
		//Godot modifiers for the AI
		bool randomMoves;
		bool UCTByWinRate;
		float expParameter;
		int maxRuns;

		struct int2 {
			int x;
			int y;
		};
		MCTS_Reasoner reasoner;
		bool reasonerInitiated = false;//stores if the reasoner has been setup yet, needed outside of constructor for godot modifier variables
		
	protected:
		static void _bind_methods();

	public:
		GDExample();
		~GDExample();

		//GD binded functions
		int AIMove(Array board);
		bool WinCheck(Array board, int slot);
		
		//GD binded variables
		bool get_random_bool() const;
		void set_random_bool(const bool p_random_bool);
		bool get_UCT_type() const;
		void set_UCT_type(const bool p_UCT_type);
		float get_exploration_parameter() const;
		void set_exploration_parameter(const float p_exploration_parameter);
		int get_max_runs() const;
		void set_max_runs(const int p_max_runs);
	};

} // namespace godot