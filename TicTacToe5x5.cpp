#include "TicTacToe5x5.h"
#include <algorithm>
#include <iostream>
#include <limits>

FivebyFiveTicTacToe::FivebyFiveTicTacToe()
	:bgf::Board<char>(5,5,BLANK){}

bool FivebyFiveTicTacToe::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK||sym==BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FivebyFiveTicTacToe::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
    int FivebyFiveTicTacToe::Count_Three(char symbol) const {
        int count = 0;

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] != symbol) {
                    continue;
                }

               
                if (j + 2 < columns &&
                    board[i][j + 1] == symbol &&
                    board[i][j + 2] == symbol) {
                    ++count;
                }

                
                if (i + 2 < rows &&
                    board[i + 1][j] == symbol &&
                    board[i + 2][j] == symbol) {
                    ++count;
                }

             
                if (i + 2 < rows && j + 2 < columns &&
                    board[i + 1][j + 1] == symbol &&
                    board[i + 2][j + 2] == symbol) {
                    ++count;
                }

                
                if (i + 2 < rows && j - 2 >= 0 &&
                    board[i + 1][j - 1] == symbol &&
                    board[i + 2][j - 2] == symbol) {
                    ++count;
                }
            }
        }

        return count;
    }
    bool FivebyFiveTicTacToe::is_win(const bgf::Player<char>& player) const {
        if (n_moves < 24) {
            return false;
        }

        char s = player.get_symbol();
        char opp = (s == 'X') ? 'O' : 'X';

        return Count_Three(s) > Count_Three(opp);
    }
    bool FivebyFiveTicTacToe::is_draw(const bgf::Player<char>& player) const {
        if (n_moves < 24) {
            return false;
        }

        char s = player.get_symbol();
        char opp = (s == 'X') ? 'O' : 'X';

        return Count_Three(s) == Count_Three(opp);
    }

    std::unique_ptr<bgf::Board<char>> FivebyFiveTicTacToe::clone() const {
        FivebyFiveTicTacToe* copy = new FivebyFiveTicTacToe();
        copy->n_moves = this->n_moves;

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                copy->board[i][j] = this->board[i][j];
            }
        }
        return std::unique_ptr<bgf::Board<char>>(copy);
    }

    std::vector<bgf::Move<char>> FivebyFiveTicTacToe::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) {
                    moves.emplace_back(i, j, symbol);
                }
            }
        }

        return moves;
    }
    FivebyFiveMinimaxPlayer::FivebyFiveMinimaxPlayer(std::string name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
    }
    char FivebyFiveMinimaxPlayer::opponent_symbol() const
    {
        return (get_symbol() == 'X') ? 'O' : 'X';
    }

    int FivebyFiveMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const
    {
        FivebyFiveTicTacToe*board5 = dynamic_cast<FivebyFiveTicTacToe*>(&sim_board);
        if (!board5) {
            return 0;
        }

        char ai_sym = get_symbol();
        char opp_sym = opponent_symbol();

        constexpr int MAX_DEPTH = 4;
        if (board5->get_n_moves() >= 24 || depth >= MAX_DEPTH) {
            int diff = board5->Count_Three(ai_sym) - board5->Count_Three(opp_sym);
            return diff * 100;
        }

        char turn_sym = is_maximizing ? ai_sym : opp_sym;
        auto moves = board5->get_valid_moves(turn_sym);
        if (moves.empty()) {
            return (board5->Count_Three(ai_sym) - board5->Count_Three(opp_sym)) * 100;
        }

        if (is_maximizing) {
            int best = std::numeric_limits<int>::min();
            for (const auto& mv : moves) {
                board5->update_board(mv);
                int score = minimax(sim_board, depth + 1, false);
                board5->undo_move(mv);
                if (score > best) {
                    best = score;
                }
            }
            return best;
        }
        else {
            int best = std::numeric_limits<int>::max();
            for (const auto& mv : moves) {
                board5->update_board(mv);
                int score = minimax(sim_board, depth + 1, true);
                board5->undo_move(mv);
                if (score < best) {
                    best = score;
                }
            }
            return best;
        }
    }
    std::optional<bgf::Move<char>> FivebyFiveMinimaxPlayer::choose_move() {
        const bgf::Board<char>* current = get_board_ptr();
        if (!current) {
            return std::nullopt;
        }

        std::unique_ptr<bgf::Board<char>> sim = current->clone();
        if (!sim) {
            return std::nullopt;
        }

        std::vector<bgf::Move<char>> moves = sim->get_valid_moves(get_symbol());
        if (moves.empty()) {
            return std::nullopt;
        }

        int best_score = std::numeric_limits<int>::min();
        std::optional<bgf::Move<char>> best_move = std::nullopt;

        for (const auto& mv : moves) {
            sim->update_board(mv);
            int score = minimax(*sim, 0, false);
            sim->undo_move(mv);

            if (!best_move || score > best_score) {
                best_score = score;
                best_move = mv;
            }
        }

        return best_move;
    }
    FivebyFiveConsoleUI::FivebyFiveConsoleUI()
        : bgf::ConsoleUI<char>(3) {
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2> FivebyFiveConsoleUI::setup_players() {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        char symbols[2] = { 'X', 'O' };

        for (int i = 0; i < 2; ++i) {
            std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);

            if (type == bgf::PlayerType::AI) {
                players[i] = std::make_shared<FivebyFiveMinimaxPlayer>(name, symbols[i]);
            }
            else if (type == bgf::PlayerType::RANDOM) {
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
            }
            else {
                players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
            }
        }

        return players;
    }

    std::optional<bgf::Move<char>> FivebyFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int r, c;
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-4): ";

        if (!(std::cin >> r >> c)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }

        return bgf::Move<char>(r, c, player.get_symbol());
    }
