#include "SUS.h"
#include <iostream>
#include <cctype>
#include <limits>

using namespace ::std;

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, blank){}

int SUSBoard::count_SUS() const {
	int count = 0;
	for ( int r = 0; r < 3; r++ )
	{
		if ( board[ r ][ 0 ] == 'S' && board[r][1] == 'U' && board[r][2] == 'S' ) {
			count++;
		}
	}

	for ( int c = 0; c < 3; c++ )
	{
		if ( board[ 0 ][ c ] == 'S' && board[1][c] == 'U' && board[2][c] == 'S' ) {
			count++;
		}
	}
	if ( board[ 0 ][ 0 ] == 'S' && board[ 1 ][ 1 ] == 'U' && board[ 2 ][ 2 ] == 'S' )
	{
		count++;
	}
	if ( board[ 0 ][ 2 ] == 'S' && board[ 1 ][ 1 ] == 'U' && board[ 2 ][ 0 ] == 'S' )
	{
		count++;
	}
	return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char sym = toupper(move.get_symbol());

	if ( !in_bounds(x, y) || board[ x ][ y ] != blank )
	{
		return false;
	}
	if ( sym != 'S' && sym != 'U' ) {
		return false;
	}

	int before_move = count_SUS();

	board[ x ][ y ] = sym;
	++n_moves;

	int after_move = count_SUS();
	int SUS_gained = after_move - before_move;

	if ( SUS_gained > 0 )
	{
		if ( n_moves % 2 == 1 ) p1score += SUS_gained;		// if the the number of moves odd p1 will gaine the points
		else p2score += SUS_gained;							// if the the number of moves even p2 will gaine the points
	}
	return true;
}

void SUSBoard::set_players_name(const string& first_name, const string& second_name) {
	p1name = first_name; 
	p2name = second_name;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
	if ( n_moves < 9 || p1score == p2score )
		return false;

	if ( player.get_name() == p1name )
		return p1score > p2score;

	if ( player.get_name() == p2name )
		return p2score > p1score;

	return false;
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
	if ( n_moves < 9 || p1score == p2score )
		return false;

	if ( player.get_name() == p1name )
		return p2score > p1score; 

	if ( player.get_name() == p2name )
		return p1score > p2score;

	return false;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
	if ( n_moves == 9 && p1score == p2score )
		return true;
	else
		return false;
}

vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
	vector<bgf::Move<char>> moves;

	for ( int i = 0; i < rows; i++ ) {
		for ( int j = 0; j < columns; j++ ) {
			if ( board[ i ][ j ] == blank ) {
				moves.push_back(bgf::Move<char>(i, j, symbol));
			}
		}
	}

	return moves;
}

int SUSBoard::get_p1score() const { return p1score; }
int SUSBoard::get_p2score() const { return p2score; }



SUSConsoleUI::SUSConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
	cout << "\n--- SUS Game Rules ---\n"
		<< "Players take turns placing 'S' or 'U' on a 3x3 board.\n"
		<< "Each 'S-U-S' sequence (row, column, or diagonal) scores 1 point.\n"
		<< "After 9 moves, highest score wins!\n\n";

	auto Create_Player = [ this ] (const string& label, char default_sym) -> shared_ptr<bgf::Player<char>> {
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
		if ( choice == 2 ) return make_shared<bgf::RandomPlayer<char>>(name, default_sym);
		return make_shared<bgf::Player<char>>(name, default_sym, bgf::PlayerType::HUMAN);
		};

	return {
		Create_Player("Player 1", 'S'),
		Create_Player("Player 2", 'U')
	};
}

optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
	int x, y;
	char sym;
	cout << player.get_name() << ", enter row (0-2), col (0-2), and letter (S or U): ";

	while ( !( cin >> x >> y >> sym ) ) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid input. Enter row (0-2), col (0-2), and letter (S or U): ";
	}

	sym = static_cast< char >( toupper(static_cast< unsigned char >( sym )) );
	if ( sym != 'S' && sym != 'U' ) {
		return nullopt;
	}

	return bgf::Move<char>(x, y, sym);
}

