#include "obstcale.h"
#include <algorithm>
#include <iostream>
#include <limits>
using namespace std;
obstaclesBoard::obstaclesBoard()
	:bgf::Board<char>(6, 6, BLANK), rng(std::random_device{}( )) {
}

bool obstaclesBoard::update_board(const bgf::Move<char>& move)
{
	int x = move.get_x();
	int y = move.get_y();
	char sym = move.get_symbol();

	if ( !in_bounds(x, y) || board[ x ][ y ] != BLANK ) {
		return false;
	}

	board[ x ][ y ] = sym;
	++n_moves;
	if ( n_moves % 2 == 0 ) {
		Random_obstacles();
	}
	return true;
}

void obstaclesBoard::Random_obstacles()
{
	std::vector<int> free_cells;
	for ( int i = 0; i < rows; i++ ) {
		for ( int j = 0; j < columns; j++ ) {
			if ( board[ i ][ j ] == BLANK ) {
				int cell_index = i * columns + j;
				free_cells.push_back(cell_index);
			}
		}
	}
	int count = 0;
	while ( count < 2 && !free_cells.empty() ) {
		std::uniform_int_distribution<int> dist(0, free_cells.size() - 1);
		int pick = dist(rng);

		int cell_index = free_cells[ pick ];
		int i = cell_index / columns;
		int j = cell_index % columns;

		board[ i ][ j ] = Obstacle;
		free_cells.erase(free_cells.begin() + pick);
		++count;

	}
}
bool obstaclesBoard::is_win(const bgf::Player<char>& player) const
{
	char sym = player.get_symbol();

	for ( int i = 0; i < rows; ++i ) {
		for ( int j = 0; j < columns; ++j ) {
			if ( board[ i ][ j ] != sym ) {
				continue;
			}

			if ( j + 3 < columns &&
				board[ i ][ j + 1 ] == sym &&
				board[ i ][ j + 2 ] == sym &&
				board[ i ][ j + 3 ] == sym ) {
				return true;
			}

			if ( i + 3 < rows &&
				board[ i + 1 ][ j ] == sym &&
				board[ i + 2 ][ j ] == sym &&
				board[ i + 3 ][ j ] == sym ) {
				return true;
			}

			if ( i + 3 < rows && j + 3 < columns &&
				board[ i + 1 ][ j + 1 ] == sym &&
				board[ i + 2 ][ j + 2 ] == sym &&
				board[ i + 3 ][ j + 3 ] == sym ) {
				return true;
			}

			if ( i + 3 < rows && j - 3 >= 0 &&
				board[ i + 1 ][ j - 1 ] == sym &&
				board[ i + 2 ][ j - 2 ] == sym &&
				board[ i + 3 ][ j - 3 ] == sym ) {
				return true;
			}
		}
	}

	return false;
}

bool obstaclesBoard::is_draw(const bgf::Player<char>& player) const
{
	for ( int i = 0; i < rows; ++i ) {
		for ( int j = 0; j < columns; j++ ) {
			if ( board[ i ][ j ] == BLANK ) {
				return false;
			}
		}
	}
	return !is_win(player);
}

std::vector<bgf::Move<char>> obstaclesBoard::get_valid_moves(char symbol) const
{
	std::vector<bgf::Move<char>> Moves;
	Moves.reserve(rows * columns);
	for ( int i = 0; i < rows; ++i ) {
		for ( int j = 0; j < columns; ++j ) {
			if ( board[ i ][ j ] == BLANK ) {
				Moves.emplace_back(i, j, symbol);
			}

		}
	}
	return Moves;
}





obstaclesBoardConsoleUI::obstaclesBoardConsoleUI()
	: bgf::ConsoleUI<char>(3)
{
}


array<shared_ptr<bgf::Player<char>>, 2> obstaclesBoardConsoleUI::setup_players()
{
	cout << "\n--- Obstacles Tic-Tac-Toe Rules ---\n"
		<< "Board: 6x6 grid.\n"
		<< "After every round (one turn for each player), 2 random cells\n"
		<< "become obstacles (#) and can no longer be used.\n"
		<< "First player to align 4 marks in a row (horizontal, vertical\n"
		<< "or diagonal) wins. If the board fills up, it's a draw.\n\n";

	array<shared_ptr<bgf::Player<char>>, 2> players;
	char symbols[ 2 ] = { 'X', 'O' };
	string labels[ 2 ] = { "Player X", "Player O" };

	for ( int i = 0; i < 2; i++ ) {
		string name = prompt_player_name(labels[ i ]);

		cout << "Choose " << labels[ i ] << " type:\n"
			<< "1. Human\n"
			<< "2. Random Computer\n> ";

		int choice;
		while ( !( cin >> choice ) || ( choice != 1 && choice != 2 ) ) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid choice. Enter 1 or 2: ";
		}

		if ( choice == 1 ) {
			players[ i ] = make_shared<bgf::Player<char>>(name, symbols[ i ], bgf::PlayerType::HUMAN);
		}
		else {
			players[ i ] = make_shared<bgf::RandomPlayer<char>>(name, symbols[ i ]);
		}
	}
	return players;
}


optional<bgf::Move<char>> obstaclesBoardConsoleUI::get_human_move(const bgf::Player<char>& player)
{
	int row, col;
	cout << "\n" << player.get_name() << " (" << player.get_symbol()
		<< "), enter row and column (0 to 5): ";


	while ( !( cin >> row >> col ) || row < 0 || row > 5 || col < 0 || col > 5 ) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid input. Please enter two numbers between 0 and 5: ";
	}

	return bgf::Move<char>(row, col, player.get_symbol());
}