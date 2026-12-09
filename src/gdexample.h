#pragma once
#include <godot_cpp/classes/sprite2d.hpp>
#include <random>
#include "MCTS_Reasoner.h"

namespace godot {

	class GDExample : public Sprite2D {
		GDCLASS(GDExample, Sprite2D)
	
	private:
		double time_passed;
		double speed;
		bool randomMoves;
		Vector2 position = Vector2(500.f, 0.f);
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

		void _process(double delta) override;
		void set_speed(const double p_speed);
		int AIMove(Array board);
		bool WinCheck(Array board, int slot);
		bool get_random_bool() const;
		void set_random_bool(const bool p_random_bool);
		double get_speed() const;
	};

} // namespace godot