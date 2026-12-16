#include "Misere_Game.h"
#include <iostream>
#include <limits>
using namespace std;

// =====================================================
//                      MisereBoard
// =====================================================

// Create a 3x3 board filled with blanks
MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK)
{
}

// Place a symbol on the board. Returns false if the move is not allowed.
bool MisereBoard::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();

    // the cell must be inside the board and empty
    if (!in_bounds(row, col) || board[row][col] != BLANK) {
        return false;
    }

    board[row][col] = move.get_symbol();
    n_moves++;
    return true;
}

// Check if the symbol has 3 in a row (row, column or diagonal)
bool MisereBoard::has_three(char sym) const
{
    // rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) {
            return true;
        }
        if (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym) {
            return true;
        }
    }

    // the two diagonals
    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) {
        return true;
    }
    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) {
        return true;
    }
    return false;
}

// Nobody wins by making 3 in a row in this game
bool MisereBoard::is_win(const bgf::Player<char>& player) const
{
    return false;
}

// A player LOSES if he makes 3 in a row of his own symbol
bool MisereBoard::is_lose(const bgf::Player<char>& player) const
{
    return has_three(player.get_symbol());
}

// Draw = all 9 cells are full and nobody lost
bool MisereBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9 && !is_lose(player);
}

// List of all cells where the computer is allowed to play
// (used by the Random Computer player)
vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// =====================================================
//                   MisereConsoleUI
// =====================================================

MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

// Ask for the names and types of the two players
array<shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players()
{
    cout << "\n--- Misere Tic-Tac-Toe Rules ---\n"
         << "Board: 3x3 grid.\n"
         << "This is the opposite of normal Tic-Tac-Toe:\n"
         << "if you place 3 of your marks in a row, column or diagonal, YOU LOSE.\n"
         << "If the board fills up and nobody lost, it's a draw.\n\n";

    array<shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };
    string labels[2] = { "Player X", "Player O" };

    for (int i = 0; i < 2; i++) {
        string name = prompt_player_name(labels[i]);

        cout << "Choose " << labels[i] << " type:\n"
             << "1. Human\n"
             << "2. Random Computer\n> ";

        int choice;
        while (!(cin >> choice) || (choice != 1 && choice != 2)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 1) {
            players[i] = make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        } else {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
    }
    return players;
}

// Ask a human player for a row and a column
optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int row, col;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column (0 to 2): ";

    // keep asking until we get two numbers between 0 and 2
    while (!(cin >> row >> col) || row < 0 || row > 2 || col < 0 || col > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}
