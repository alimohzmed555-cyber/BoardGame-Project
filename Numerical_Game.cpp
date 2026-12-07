#include "Numerical_Game.h"
#include <iostream>
#include <limits>

using namespace::std;

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, 0) {
	used_numbers.fill(false);
}
bool NumericalBoard::check_line(int a, int b, int c) const {
	return ( a != 0 && b != 0 && c != 0 ) && ( a + b + c == 15 );
}
bool NumericalBoard::update_board(const bgf::Move<int>& move) {
	int x = move.get_x();
	int y = move.get_y();
	int num = move.get_symbol();

	if ( !in_bounds(x, y) || board[ x ][ y ] != 0 ) {
		return false;
	}
	if ( num < 1 || num > 9 || used_numbers[ num ] ) {
		return false;
	}

	bool is_player1_turn = ( n_moves % 2 == 0 );
	if ( is_player1_turn && ( num % 2 == 0 ) ) return false;
	if ( !is_player1_turn && ( num % 2 != 0 ) ) return false;

	board[ x ][ y ] = num;
	used_numbers[ num ] = true;
	n_moves++;
	return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
	for ( int i = 0; i < 3; ++i ) {
		if ( check_line(board[ i ][ 0 ], board[ i ][ 1 ], board[ i ][ 2 ]) ) return true; 
		if ( check_line(board[ 0 ][ i ], board[ 1 ][ i ], board[ 2 ][ i ]) ) return true; 
	}
	if ( check_line(board[ 0 ][ 0 ], board[ 1 ][ 1 ], board[ 2 ][ 2 ]) ) return true;
	if ( check_line(board[ 0 ][ 2 ], board[ 1 ][ 1 ], board[ 2 ][ 0 ]) ) return true;

	return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
	return ( n_moves == 9 && !is_win(player) );
}

vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
	vector<bgf::Move<int>> valid_moves;
	int expected_parity = symbol % 2;

	for ( int i = 0; i < rows; ++i ) {
		for ( int j = 0; j < columns; ++j ) {
			if ( board[ i ][ j ] == 0 ) {
				for ( int num = 1; num <= 9; ++num ) {
					if ( !used_numbers[ num ] && ( num % 2 == expected_parity ) ) {
						valid_moves.emplace_back(i, j, num);
					}
				}
			}
		}
	}
	return valid_moves;
}

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {};

array<shared_ptr<bgf::Player<int>>, 2>NumericalConsoleUI::setup_players() {
	cout << "\n--- Numerical Tic-Tac-Toe Rules ---\n"
		<< "Player 1 uses ODD numbers:  1, 3, 5, 7, 9\n"
		<< "Player 2 uses EVEN numbers: 2, 4, 6, 8\n"
		<< "First to reach a sum of 15 in a row, column, or diagonal wins!\n\n";
	auto Create_Player = [this](const string& label, int symbol) -> shared_ptr<bgf::Player<int>> {
		string name = prompt_player_name(label);
		cout << "Choose " << label << " type:\n"
			<< "1. Human\n"
			<< "2. Random Computer\n> ";
		int choice = 1;
		while ( !( cin >> choice ) || ( choice != 1 && choice != 2 ) ) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid choice. Enter 1 or 2: ";
		}
		if ( choice == 2 ) return make_shared<bgf::RandomPlayer<int>>(name, symbol);
		return make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
	};
	return {
		Create_Player("Player 1 (Odd)", 1),
		Create_Player("Player 2 (Even)", 2)
	};
};

optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
	int x, y, num;
	cout << player.get_name() << ", enter row (0-2), col (0-2), and number: ";

	while ( !( cin >> x >> y >> num ) ) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid input. Enter three integers (row col number): ";
	}
	return bgf::Move<int>(x, y, num);
};