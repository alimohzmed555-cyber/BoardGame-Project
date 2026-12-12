#pragma once

#include "BoardGame_Framework.h"
#include <vector>
#include <memory>
#include <optional>
#include <string>

using namespace ::std;

class Board4x4 : public bgf::Board<char> {
public:
	Board4x4();

	bool update_board(const bgf::Move<char>& move) override;
	bool undo_move(const bgf::Move<char>& move) override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;

	vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	unique_ptr<bgf::Board<char>> clone() const override;

	bool has_three_in_a_row(char sym) const;

};

class SmartAIPlayer4x4 : public bgf::Player<char> {
private:
	int max_depth;
	int minimax(Board4x4& board, int depth, int alpha, int beta, bool is_maximizing, char ai_sym, char opp_sym);

public:
	SmartAIPlayer4x4(string name, char symbol, int depth = 5);
	optional<bgf::Move<char>> choose_move() override;
};

class ConsoleUI4x4 : public bgf::ConsoleUI<char> {
public:
	ConsoleUI4x4();
	array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
	optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};