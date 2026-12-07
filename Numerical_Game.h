#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <vector>
#include <memory>
#include <optional>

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

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
	NumericalConsoleUI();
	array<shared_ptr<bgf::Player<int>>, 2> setup_players() override;
	optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};

void play_numerical();