#include "Memory.h"
#include <cctype>
#include <iostream>
#include <limits>

using namespace ::std;

MemoryBoard::MemoryBoard()
	: bgf::Board<char>(SIZE, SIZE, ' ') {
	for ( int r = 0; r < SIZE; ++r ) {
		for ( int c = 0; c < SIZE; ++c ) {
			real_board[ r ][ c ] = ' ';
		}
	}
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
	int r = move.get_x();
	int c = move.get_y();
	char sym = toupper(move.get_symbol());

	if ( r < 0 || r >= SIZE || c < 0 || c >= SIZE ) return false;
	if ( sym != 'X' && sym != 'O' ) return false;
	if ( real_board[ r ][ c ] != ' ' ) return false;

	for ( int i = 0; i < SIZE; ++i ) {
		for ( int j = 0; j < SIZE; ++j ) {
			if ( real_board[ i ][ j ] != ' ' ) {
				board[ i ][ j ] = hidden_marker;
			}
		}
	}

	real_board[ r ][ c ] = sym;
	board[ r ][ c ] = sym;
	++n_moves;
	return true;
}

bool MemoryBoard::has_three_in_a_row(char sym) const {
	for ( int i = 0; i < SIZE; ++i ) {
		if ( real_board[ i ][ 0 ] == sym && real_board[ i ][ 1 ] == sym && real_board[ i ][ 2 ] == sym ) {
			return true;
		}
		if ( real_board[ 0 ][ i ] == sym && real_board[ 1 ][ i ] == sym && real_board[ 2 ][ i ] == sym ) {
			return true;
		}
	}

	if ( real_board[ 0 ][ 0 ] == sym && real_board[ 1 ][ 1 ] == sym && real_board[ 2 ][ 2 ] == sym ) {
		return true;
	}
	if ( real_board[ 0 ][ 2 ] == sym && real_board[ 1 ][ 1 ] == sym && real_board[ 2 ][ 0 ] == sym ) {
		return true;
	}

	return false;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
	char sym = toupper(player.get_symbol());
	return has_three_in_a_row(sym);
}

bool MemoryBoard::is_lose(const bgf::Player<char>& player) const {
	char sym = toupper(player.get_symbol());
	char opp = ( sym == 'X' ) ? 'O' : 'X';
	return has_three_in_a_row(opp);
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
	return n_moves >= SIZE * SIZE && !is_win(player) && !is_lose(player);
}

bool MemoryBoard::game_is_over(const bgf::Player<char>& player) const {
	return is_win(player) || is_lose(player) || is_draw(player);
}

vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
	vector<bgf::Move<char>> moves;
	char sym = toupper(symbol);

	for ( int r = 0; r < SIZE; ++r ) {
		for ( int c = 0; c < SIZE; ++c ) {
			if ( real_board[ r ][ c ] == ' ' ) {
				moves.emplace_back(r, c, sym);
			}
		}
	}
	return moves;
}

unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
	return make_unique<MemoryBoard>(*this);
}

char MemoryBoard::get_real_cell(int r, int c) const {
	if ( r < 0 || r >= SIZE || c < 0 || c >= SIZE ) {
		return ' ';
	}
	return real_board[ r ][ c ];
}

char MemoryBoard::get_hidden_marker() const {
	return hidden_marker;
}

MemoryConsoleUI::MemoryConsoleUI()
	: bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
	cout << "\n--- Memory Rules ---\n"
		<< "Each move briefly shows your mark, then previously placed marks become '*'.\n"
		<< "Remember where 'X' and 'O' are hidden and align 3 in a row to win!\n\n";

	auto create_player = [ this ] (const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
		string name = prompt_player_name(label);

		int choice = 1;
		cout << "Choose " << label << " type:\n"
			<< "  1. Human\n"
			<< "  2. Random Computer\n"
			<< "Enter choice (1 or 2): ";

		while ( !( cin >> choice ) || ( choice != 1 && choice != 2 ) ) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid choice. Please enter 1 or 2: ";
		}
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		if ( choice == 2 ) {
			return make_shared<bgf::RandomPlayer<char>>(name, symbol);
		}
		else {
			return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
		}
		};

	return {
		create_player("Player 1", 'X'),
		create_player("Player 2", 'O')
	};
}

optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
	int r, c;
	char sym = toupper(player.get_symbol());
	cout << "\n" << player.get_name() << " (" << sym
		<< "), enter row and column (0 to 2): ";

	while ( !( cin >> r >> c ) || r < 0 || r > 2 || c < 0 || c > 2 ) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid input. Please enter row and column between 0 and 2: ";
	}

	return bgf::Move<char>(r, c, sym);
}