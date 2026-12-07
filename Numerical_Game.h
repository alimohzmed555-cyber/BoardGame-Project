#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <vector>

using namespace :: std;

class NumericalBoard : public bgf::Board<int> {
private:
	array<bool, 10> used_numbers{};
	bool check_line(int a, int b, int c) const;
public:
	NumericalBoard();
	bool update_board(const bgf::Move<int>& move) override;
	bool is_win(const bgf::Player<int>& player) const override;
	bool is_draw(const bgf::Player<int>& player) const override;
	vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};