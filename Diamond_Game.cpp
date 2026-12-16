#include "Diamond_Game.h"
#include <cstdlib>
#include <iostream>
#include <limits>
using namespace std;

// =====================================================
//  Helper: is the cell (row, col) inside the diamond?
//  The center of the 5x5 grid is (2, 2). A cell is in the
//  diamond if its distance from the center is at most 2.
// =====================================================
static bool in_diamond(int row, int col)
{
    return abs(row - 2) + abs(col - 2) <= 2;
}

// =====================================================
//                     DiamondBoard
// =====================================================

// Create a 5x5 board: diamond cells are empty, the other cells are blocked
DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLANK)
{
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (!in_diamond(i, j)) {
                board[i][j] = OUTSIDE;
            }
        }
    }
}

// Place a symbol on the board. Returns false if the move is not allowed.
bool DiamondBoard::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();

    // the cell must be inside the board and empty
    // (cells outside the diamond are '#', so they are rejected too)
    if (!in_bounds(row, col) || board[row][col] != BLANK) {
        return false;
    }

    board[row][col] = move.get_symbol();
    n_moves++;
    return true;
}

// Returns the length of the longest line of 'sym' in one direction.
//
// Directions we use:
//   (0, 1)   -> horizontal
//   (1, 0)   -> vertical
//   (1, 1)   -> diagonal
//   (1, -1)  -> other diagonal
int DiamondBoard::longest_line(char sym, int d_row, int d_col) const
{
    int longest = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            // count how many symbols we find in a row starting from (i, j)
            int count = 0;
            int r = i;
            int c = j;
            while (in_bounds(r, c) && board[r][c] == sym) {
                count++;
                r += d_row;
                c += d_col;
            }

            if (count > longest) {
                longest = count;
            }
        }
    }
    return longest;
}

// The player wins if he has a line of 3 and a line of 4 in different directions
bool DiamondBoard::is_win(const bgf::Player<char>& player) const
{
    char sym = player.get_symbol();

    int d_row[4] = { 0, 1, 1, 1 };
    int d_col[4] = { 1, 0, 1, -1 };

    // longest line of the player in each of the 4 directions
    int longest[4];
    for (int d = 0; d < 4; d++) {
        longest[d] = longest_line(sym, d_row[d], d_col[d]);
    }

    // look for a line of 3 in one direction and a line of 4 in another direction
    for (int a = 0; a < 4; a++) {
        for (int b = 0; b < 4; b++) {
            if (a != b && longest[a] >= 3 && longest[b] >= 4) {
                return true;
            }
        }
    }
    return false;
}

// Draw = all 13 cells of the diamond are full and nobody won
bool DiamondBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 13 && !is_win(player);
}

// List of all cells where the computer is allowed to play
// (used by the Random Computer player)
vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// =====================================================
//                  DiamondConsoleUI
// =====================================================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

// Ask for the names and types of the two players
array<shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players()
{
    cout << "\n--- Diamond Tic-Tac-Toe Rules ---\n"
         << "Board: 5x5 grid, but only the diamond-shaped cells can be used\n"
         << "(the cells marked with # are blocked).\n"
         << "To win you must complete a line of 3 AND a line of 4 of your marks\n"
         << "at the same time. The two lines must be in different directions,\n"
         << "but they can share one common mark.\n"
         << "If all the diamond cells are full and nobody won, it's a draw.\n\n";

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
optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int row, col;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column (0 to 4): ";

    // keep asking until we get two numbers between 0 and 4
    while (!(cin >> row >> col) || row < 0 || row > 4 || col < 0 || col > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}
