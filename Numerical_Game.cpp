#include "Numerical_Game.h"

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