#include "TicTacToe4x4.h"
#include <cmath>
#include <algorithm>
#include <limits>

using namespace ::std;

Board4x4::Board4x4() : bgf::Board<char>(4, 4, ' ') {
	board[ 0 ] = { 'O', 'X', 'O', 'X' };
	board[ 3 ] = { 'X', 'O', 'X', 'O' };
}

bool Board4x4::update_board(const bgf::Move<char>& move) {
	if ( !move.has_origin() ) return false;

	int from_x = move.get_from_x().value();
	int from_y = move.get_from_y().value();
	int to_x = move.get_x();
	int to_y = move.get_y();
	char sym = move.get_symbol();
	if ( !in_bounds(from_x, from_y) || !in_bounds(to_x, to_y) ) return false;

	if ( board[ from_x ][ from_y ] != sym || board[ to_x ][ to_y ] != ' ' ) return false;

	int dist = std::abs(to_x - from_x) + std::abs(to_y - from_y);
	if ( dist != 1 ) return false;


	board[ from_x ][ from_y ] = ' ';
	board[ to_x ][ to_y ] = sym;
	n_moves++;
	return true;
}

bool Board4x4::undo_move(const bgf::Move<char>& move) {
	if ( !move.has_origin() ) return false;

	int from_x = move.get_from_x().value();
	int from_y = move.get_from_y().value();
	int to_x = move.get_x();
	int to_y = move.get_y();
	char sym = move.get_symbol();

	if ( !in_bounds(from_x, from_y) || !in_bounds(to_x, to_y) ) return false;
	if ( board[ to_x ][ to_y ] != sym || board[ from_x ][ from_y ] != ' ' ) return false;

	board[ to_x ][ to_y ] = ' ';
	board[ from_x ][ from_y ] = sym;
	n_moves--;
	return true;
}

bool Board4x4::has_three_in_a_row(char sym) const {
	for ( int r = 0; r < 4; ++r ) {
		for ( int c = 0; c <= 1; ++c ) {
			if ( board[ r ][ c ] == sym && board[ r ][ c + 1 ] == sym && board[ r ][ c + 2 ] == sym )
				return true;
		}
	}
	for ( int c = 0; c < 4; ++c ) {
		for ( int r = 0; r <= 1; ++r ) {
			if ( board[ r ][ c ] == sym && board[ r + 1 ][ c ] == sym && board[ r + 2 ][ c ] == sym )
				return true;
		}
	}
	for ( int r = 0; r <= 1; ++r ) {
		for ( int c = 0; c <= 1; ++c ) {
			if ( board[ r ][ c ] == sym && board[ r + 1 ][ c + 1 ] == sym && board[ r + 2 ][ c + 2 ] == sym )
				return true;
		}
	}
	for ( int r = 0; r <= 1; ++r ) {
		for ( int c = 2; c <= 3; ++c ) {
			if ( board[ r ][ c ] == sym && board[ r + 1 ][ c - 1 ] == sym && board[ r + 2 ][ c - 2 ] == sym )
				return true;
		}
	}

	return false;
}

bool Board4x4::is_win(const bgf::Player<char>& player) const {
	return has_three_in_a_row(player.get_symbol());
}

bool Board4x4::is_draw(const bgf::Player<char>& player) const {
	if ( get_valid_moves(player.get_symbol()).empty() ) return true;
	return n_moves >= 100;
}

vector<bgf::Move<char>> Board4x4::get_valid_moves(char symbol) const {
	vector<bgf::Move<char>> moves;
	const int dx[ 4 ] = { -1, 1, 0, 0 };
	const int dy[ 4 ] = { 0, 0, -1, 1 };

	for ( int r = 0; r < 4; ++r ) {
		for ( int c = 0; c < 4; ++c ) {
			if ( board[ r ][ c ] == symbol ) {
				for ( int d = 0; d < 4; ++d ) {
					int nr = r + dx[ d ];
					int nc = c + dy[ d ];
					if ( in_bounds(nr, nc) && board[ nr ][ nc ] == ' ' ) {
						moves.emplace_back(nr, nc, symbol, r, c);
					}
				}
			}
		}
	}
	return moves;
}

unique_ptr<bgf::Board<char>> Board4x4::clone() const {
	return std::make_unique<Board4x4>(*this);
}
// smart AI
SmartAIPlayer4x4::SmartAIPlayer4x4(std::string name, char symbol, int depth)
	: bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI), max_depth(depth) {}

int SmartAIPlayer4x4::minimax(Board4x4& board, int depth, int alpha, int beta, bool is_maximizing, char ai_sym, char opp_sym) {
	if ( board.has_three_in_a_row(ai_sym) ) return 100 + depth;
	if ( board.has_three_in_a_row(opp_sym) ) return -100 - depth;
	if ( depth == 0 ) return 0;

	char current_sym = is_maximizing ? ai_sym : opp_sym;
	auto moves = board.get_valid_moves(current_sym);
	if ( moves.empty() ) return 0;

	if ( is_maximizing ) {
		int max_eval = std::numeric_limits<int>::min();
		for ( const auto& move : moves ) {
			board.update_board(move);
			int eval = minimax(board, depth - 1, alpha, beta, false, ai_sym, opp_sym);
			board.undo_move(move);
			max_eval = std::max(max_eval, eval);
			alpha = std::max(alpha, eval);
			if ( beta <= alpha ) break;
		}
		return max_eval;
	}
	else {
		int min_eval = std::numeric_limits<int>::max();
		for ( const auto& move : moves ) {
			board.update_board(move);
			int eval = minimax(board, depth - 1, alpha, beta, true, ai_sym, opp_sym);
			board.undo_move(move);
			min_eval = std::min(min_eval, eval);
			beta = std::min(beta, eval);
			if ( beta <= alpha ) break;
		}
		return min_eval;
	}
}

optional<bgf::Move<char>> SmartAIPlayer4x4::choose_move() {
	const auto* base_board = get_board_ptr();
	if ( !base_board ) return nullopt;

	auto cloned_ptr = base_board->clone();
	auto* board = dynamic_cast< Board4x4* >( cloned_ptr.get() );
	if ( !board ) return std::nullopt;

	char ai_sym = get_symbol();
	char opp_sym = ( ai_sym == 'X' ) ? 'O' : 'X';

	auto moves = board->get_valid_moves(ai_sym);
	if ( moves.empty() ) return std::nullopt;

	int best_val = std::numeric_limits<int>::min();
	bgf::Move<char> best_move = moves[ 0 ];

	for ( const auto& move : moves ) {
		board->update_board(move);
		int move_val = minimax(*board, max_depth - 1, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false, ai_sym, opp_sym);
		board->undo_move(move);

		if ( move_val > best_val ) {
			best_val = move_val;
			best_move = move;
		}
	}

	return best_move;
}

// console UI

ConsoleUI4x4::ConsoleUI4x4() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> ConsoleUI4x4::setup_players() {
	array<shared_ptr<bgf::Player<char>>, 2> players;
	char symbols[ 2 ] = { 'X', 'O' };

	for ( int i = 0; i < 2; ++i ) {
		string label = "Player " + to_string(i + 1) + " (" + symbols[ i ] + ")";
		string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);

		if ( type == bgf::PlayerType::RANDOM ) {
			players[ i ] = make_shared<bgf::RandomPlayer<char>>(name, symbols[ i ]);
		}
		else if ( type == bgf::PlayerType::AI ) {
			players[ i ] = make_shared<SmartAIPlayer4x4>(name, symbols[ i ], 5);
		}
		else {
			players[ i ] = make_shared<bgf::Player<char>>(name, symbols[ i ], bgf::PlayerType::HUMAN);
		}
	}
	return players;
}

optional<bgf::Move<char>> ConsoleUI4x4::get_human_move(const bgf::Player<char>& player) {
	int from_x, from_y, to_x, to_y;
	cout << player.get_name() << " (" << player.get_symbol()
		<< "), enter move (from_row from_col to_row to_col): ";

	if ( !( cin >> from_x >> from_y >> to_x >> to_y ) ) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return nullopt;
	}

	return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}