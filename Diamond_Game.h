#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Diamond Tic-Tac-Toe: a 5x5 grid where only the diamond-shaped cells can be used.
// To win you need a line of 3 AND a line of 4 in two different directions.
class DiamondBoard : public bgf::Board<char>
{
private:
	static constexpr char BLANK = ' ';     // empty cell inside the diamond
	static constexpr char OUTSIDE = '#';   // cell outside the diamond (cannot be used)

	int longest_line(char sym, int d_row, int d_col) const;

public:
	DiamondBoard();
	bool update_board(const bgf::Move<char>& move) override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char>
{
public:
	DiamondConsoleUI();
	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
	std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
