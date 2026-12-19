#pragma once
#include <godot_cpp/classes/sprite2d.hpp>
#include <random>
#include "MCTS_Reasoner.h"

namespace godot {

	class GDExample : public Sprite2D {
		GDCLASS(GDExample, Sprite2D)
	
	private:
		bool randomMoves;
		struct int2 {
			int x;
			int y;
		};
		MCTS_Reasoner reasoner;
		
	protected:
		static void _bind_methods();

	public:
		GDExample();
		~GDExample();

		int AIMove(Array board);
		bool WinCheck(Array board, int slot);
		bool get_random_bool() const;
		void set_random_bool(const bool p_random_bool);
	};

} // namespace godot