#pragma once

#include "BoardGame_Framework.h"
#include <vector>
#include <memory>
#include <optional>
#include <string>

class PyramidBoard : public bgf::Board<char> {
private:
	bool is_valid_pyramid_cell(int r, int c) const;

public:
	PyramidBoard();

	bool update_board(const bgf::Move<char>& move) override;
	bool undo_move(const bgf::Move<char>& move) override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;

	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	std::unique_ptr<bgf::Board<char>> clone() const override;

	bool has_three_in_a_row(char sym) const;
};

class SmartAIPlayerPyramid : public bgf::Player<char> {
private:
	int minimax(PyramidBoard& board, int depth, int alpha, int beta, bool is_maximizing, char ai_sym, char opp_sym);

public:
	SmartAIPlayerPyramid(std::string name, char symbol);
	std::optional<bgf::Move<char>> choose_move() override;
};

class PyramidConsoleUI : public bgf::ConsoleUI<char> {
public:
	PyramidConsoleUI();
	void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
	std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};