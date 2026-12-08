#include "obstcale.h"
#include <algorithm>
#include <iostream>
#include <limits>
obstaclesBoard::obstaclesBoard()
	:bgf::Board<char>(6, 6, BLANK), rng(std::random_device{}()) {
}

bool obstaclesBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    if (n_moves % 2 ==0) {
        Random_obstacles();
    }
    return true;
}

void obstaclesBoard::Random_obstacles()
{
    std::vector<int> free_cells;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                int cell_index = i * columns + j;
                free_cells.push_back(cell_index);
            }
        }
    }
    int count = 0;
    while (count < 2 && !free_cells.empty()) {
        std::uniform_int_distribution<int> dist(0, free_cells.size() - 1);
        int pick = dist(rng);
        
        int cell_index = free_cells[pick];
        int i = cell_index / columns;
        int j = cell_index % columns;

        board[i][j] = Obstacle;
        free_cells.erase(free_cells.begin() + pick);
        ++count;

    }  
}
bool obstaclesBoard::is_win(const bgf::Player<char>& player) const
{
        char sym = player.get_symbol();

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] != sym) {
                    continue;
                }

                if (j+ 3 < columns &&
                    board[i][j + 1] == sym &&
                    board[i][j + 2] == sym &&
                    board[i][j + 3] == sym) {
                    return true;
                }

                if (i+ 3 < rows &&
                    board[i + 1][j] == sym &&
                    board[i + 2][j] == sym &&
                    board[i + 3][j] == sym) {
                    return true;
                }

                if (i + 3 < rows && j + 3 < columns &&
                    board[i + 1][j + 1] == sym &&
                    board[i + 2][j + 2] == sym &&
                    board[i + 3][j + 3] == sym) {
                    return true;
                }

                if (i + 3 < rows && j - 3 >= 0 &&
                    board[i + 1][j - 1] == sym &&
                    board[i + 2][j - 2] == sym &&
                    board[i + 3][j - 3] == sym) {
                    return true;
                }
            }
        }

        return false;
    }

bool obstaclesBoard::is_draw(const bgf::Player<char>& player) const
{
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                return false;
            }
        }
   }
    return !is_win(player);
}

std::vector<bgf::Move<char>> obstaclesBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> Moves;
    Moves.reserve(rows*columns);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                Moves.emplace_back(i ,j,symbol);
            }
            
        }
    }
    return Moves;
}


