#include "Word_TicTacToe.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

WordTicTacToeBoard::WordTicTacToeBoard(const std::string& dict_file)
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dict_file);
}

void WordTicTacToeBoard::load_dictionary(const std::string& filename) {
    dictionary.clear();

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Cannot open file: " << filename << "\n";
        return;
    }

    std::string word;
    while (file >> word) {
        for (int i = 0; i < static_cast<int>(word.size()); ++i) {
            word[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(word[i])));
        }
        if (word.size() == 3) {
            dictionary.push_back(word);
        }
    }
}

bool WordTicTacToeBoard::is_valid_line(char a, char b, char c) const {
    if (a == BLANK || b == BLANK || c == BLANK) {
        return false;
    }

    std::string word = "";
    word += static_cast<char>(std::toupper(static_cast<unsigned char>(a)));
    word += static_cast<char>(std::toupper(static_cast<unsigned char>(b)));
    word += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));

    return std::find(dictionary.begin(), dictionary.end(), word) != dictionary.end();
}

bool WordTicTacToeBoard::forms_valid_word() const {
    for (int i = 0; i < 3; ++i) {
        if (is_valid_line(board[i][0], board[i][1], board[i][2])) {
            return true;
        }
        if (is_valid_line(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    if (is_valid_line(board[0][0], board[1][1], board[2][2])) {
        return true;
    }

    if (is_valid_line(board[0][2], board[1][1], board[2][0])) {
        return true;
    }

    return false;
}

bool WordTicTacToeBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char ch = move.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != BLANK) {
        return false;
    }

    if (!std::isalpha(static_cast<unsigned char>(ch))) {
        return false;
    }

    board[r][c] = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    n_moves++;
    return true;
}

bool WordTicTacToeBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!in_bounds(r, c) || board[r][c] == BLANK) {
        return false;
    }

    board[r][c] = BLANK;
    if (n_moves > 0) {
        n_moves--;
    }
    return true;
}

bool WordTicTacToeBoard::is_win(const bgf::Player<char>& player) const {
    return forms_valid_word();
}

bool WordTicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves >= rows * columns) && !forms_valid_word();
}

std::unique_ptr<bgf::Board<char>> WordTicTacToeBoard::clone() const {
    auto copy = std::make_unique<WordTicTacToeBoard>();
    copy->dictionary = dictionary;
    copy->board = board;
    copy->n_moves = n_moves;
    return copy;
}

std::vector<bgf::Move<char>> WordTicTacToeBoard::get_valid_moves(char letter) const {
    std::vector<bgf::Move<char>> moves;
    char ch = std::isalpha(static_cast<unsigned char>(letter))
        ? static_cast<char>(std::toupper(static_cast<unsigned char>(letter)))
        : 'A';

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                moves.push_back(bgf::Move<char>(r, c, ch));
            }
        }
    }
    return moves;
}

WordRandomPlayer::WordRandomPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::RANDOM),
    rng(std::random_device{}()) {
}

std::optional<bgf::Move<char>> WordRandomPlayer::choose_move() {
    const bgf::Board<char>* b = get_board_ptr();
    if (b == nullptr) {
        return std::nullopt;
    }

    std::uniform_int_distribution<int> letter_dist(0, 25);
    char random_letter = static_cast<char>('A' + letter_dist(rng));

    std::vector<bgf::Move<char>> moves = b->get_valid_moves(random_letter);
    if (moves.empty()) {
        return std::nullopt;
    }

    std::uniform_int_distribution<int> move_dist(0, static_cast<int>(moves.size()) - 1);
    return moves[move_dist(rng)];
}

WordMinimaxPlayer::WordMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

int WordMinimaxPlayer::evaluate_board(const bgf::Board<char>& sim_board, char ai_letter) const {
    const WordTicTacToeBoard* wb = dynamic_cast<const WordTicTacToeBoard*>(&sim_board);
    if (wb == nullptr) {
        return 0;
    }

    if (wb->forms_valid_word()) {
        return 100;
    }

    if (wb->get_n_moves() >= 9) {
        return 0;
    }

    int score = 0;
    const auto& g = wb->get_board_matrix();
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (g[r][c] == ai_letter) {
                score += 2;
            }
        }
    }
    return score;
}

int WordMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing, char ai_letter) const {
    const WordTicTacToeBoard* wb = dynamic_cast<const WordTicTacToeBoard*>(&sim_board);
    if (wb == nullptr) {
        return 0;
    }

    if (wb->forms_valid_word()) {
        if (is_maximizing) {
            return -100 - depth;
        }
        else {
            return 100 + depth;
        }
    }

    if (depth >= MAX_DEPTH || wb->get_n_moves() >= 9) {
        return evaluate_board(sim_board, ai_letter);
    }

    std::vector<char> letters = { 'A', 'E', 'I', 'O', 'U', 'S', 'T', 'N' };

    if (is_maximizing) {
        int best = -10000;
        for (int i = 0; i < static_cast<int>(letters.size()); ++i) {
            std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(letters[i]);
            for (int j = 0; j < static_cast<int>(moves.size()); ++j) {
                sim_board.update_board(moves[j]);
                int score = minimax(sim_board, depth + 1, false, ai_letter);
                sim_board.undo_move(moves[j]);
                if (score > best) {
                    best = score;
                }
            }
        }
        return best;
    }
    else {
        int best = 10000;
        for (int i = 0; i < static_cast<int>(letters.size()); ++i) {
            std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(letters[i]);
            for (int j = 0; j < static_cast<int>(moves.size()); ++j) {
                sim_board.update_board(moves[j]);
                int score = minimax(sim_board, depth + 1, true, ai_letter);
                sim_board.undo_move(moves[j]);
                if (score < best) {
                    best = score;
                }
            }
        }
        return best;
    }
}

std::optional<bgf::Move<char>> WordMinimaxPlayer::choose_move() {
    const bgf::Board<char>* b = get_board_ptr();
    if (b == nullptr) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> sim = b->clone();
    if (sim == nullptr) {
        return std::nullopt;
    }

    std::vector<char> letters = { 'A', 'E', 'I', 'O', 'U', 'S', 'T', 'N', 'R', 'D' };
    int best_score = -100000;
    bool has_best = false;
    bgf::Move<char> best_move(0, 0, 'A');

    for (int i = 0; i < static_cast<int>(letters.size()); ++i) {
        std::vector<bgf::Move<char>> moves = sim->get_valid_moves(letters[i]);
        for (int j = 0; j < static_cast<int>(moves.size()); ++j) {
            sim->update_board(moves[j]);

            const WordTicTacToeBoard* wsim = dynamic_cast<const WordTicTacToeBoard*>(sim.get());
            int score = 0;
            if (wsim != nullptr && wsim->forms_valid_word()) {
                score = 1000;
            }
            else {
                score = minimax(*sim, 1, false, get_symbol());
            }

            sim->undo_move(moves[j]);

            if (!has_best || score > best_score) {
                best_score = score;
                best_move = moves[j];
                has_best = true;
            }
        }
    }

    if (has_best) {
        return best_move;
    }

    std::vector<bgf::Move<char>> fallback = b->get_valid_moves('A');
    if (!fallback.empty()) {
        return fallback[0];
    }
    return std::nullopt;
}

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::string labels[2] = { "Player 1", "Player 2" };
    char symbols[2] = { 'A', 'B' };

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<WordRandomPlayer>(name, symbols[i]);
        }
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<WordMinimaxPlayer>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r = 0;
    int c = 0;
    char ch = ' ';

    std::cout << player.get_name() << ", enter row (0-2), column (0-2), and letter (A-Z): ";
    if (!(std::cin >> r >> c >> ch)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    if (!std::isalpha(static_cast<unsigned char>(ch))) {
        return std::nullopt;
    }

    return bgf::Move<char>(r, c, static_cast<char>(std::toupper(static_cast<unsigned char>(ch))));
}