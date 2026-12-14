#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>

class WordTicTacToeBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::vector<std::string> dictionary;

    void load_dictionary(const std::string& filename);
    bool is_valid_line(char a, char b, char c) const;
    

public:
     WordTicTacToeBoard(const std::string& dict_file = "dic.txt");

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool forms_valid_word() const;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char letter) const override;
};

class WordRandomPlayer : public bgf::Player<char> {
private:
    std::mt19937 rng;

public:
    WordRandomPlayer(std::string name, char symbol = 'A');
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 2;

    int evaluate_board(const bgf::Board<char>& sim_board, char ai_letter) const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing, char ai_letter) const;

public:
    WordMinimaxPlayer(std::string name, char symbol = 'A');
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};