#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <optional>
#include <memory>
#include <string>

using namespace ::std;

class SUSBoard : public bgf::Board<char> {
private:
	static constexpr char blank = ' ';
	int p1score = 0;
	int p2score = 0;
	string p1name;									//To compare the active name in case of winning
	string p2name;									//To compare the active name in case of winning
	int count_SUS() const;

public:
	SUSBoard();
	bool update_board(const bgf::Move<char>& move) override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_lose(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
	int get_p1score() const;
	int get_p2score() const;
	void set_players_name(const string& first_name, const string& second_name);

	unique_ptr<bgf::Board<char>> clone() const override;

	vector<bgf::Move<char>> get_all_possible_moves() const;
};

class SUSSmartAIPlayer : public bgf::Player<char> {
private:
	int evaluate(const SUSBoard& simBoard, bool aiIsP1) const;
	int minimax(SUSBoard& simBoard, int depth, int maxDepth,
		bool isMaximizing, int alpha, int beta, bool aiIsP1) const;

public:
	SUSSmartAIPlayer(string name, char symbol);
	optional<bgf::Move<char>> choose_move() override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
	SUSConsoleUI();
	array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
	optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

void Play_SUS();