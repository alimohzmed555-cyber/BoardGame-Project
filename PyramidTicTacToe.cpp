#include "PyramidTicTacToe.h"
#include <algorithm>
#include <limits>
#include <iostream>
#include <iomanip>


PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, '#') {
	for ( int r = 0; r < 3; ++r ) {
		for ( int c = 0; c < 5; ++c ) {
			if ( is_valid_pyramid_cell(r, c) ) {
				board[ r ][ c ] = ' ';
			}
		}
	}
}

bool PyramidBoard::is_valid_pyramid_cell(int r, int c) const {
	if ( !in_bounds(r, c) ) return false;
	if ( r == 0 ) return c == 2;
	if ( r == 1 ) return c >= 1 && c <= 3;
	if ( r == 2 ) return c >= 0 && c <= 4;
	return false;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
	int r = move.get_x();
	int c = move.get_y();
	char sym = move.get_symbol();

	if ( !is_valid_pyramid_cell(r, c) ) return false;
	if ( board[ r ][ c ] != ' ' ) return false;

	board[ r ][ c ] = sym;
	n_moves++;
	return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
	int r = move.get_x();
	int c = move.get_y();
	char sym = move.get_symbol();

	if ( !is_valid_pyramid_cell(r, c) ) return false;
	if ( board[ r ][ c ] != sym ) return false;

	board[ r ][ c ] = ' ';
	n_moves--;
	return true;
}

bool PyramidBoard::has_three_in_a_row(char sym) const {
	if ( board[ 0 ][ 2 ] == sym && board[ 1 ][ 2 ] == sym && board[ 2 ][ 2 ] == sym )
		return true;
	if ( board[ 0 ][ 2 ] == sym && board[ 1 ][ 1 ] == sym && board[ 2 ][ 0 ] == sym )
		return true;
	if ( board[ 0 ][ 2 ] == sym && board[ 1 ][ 3 ] == sym && board[ 2 ][ 4 ] == sym )
		return true;
	if ( board[ 1 ][ 1 ] == sym && board[ 1 ][ 2 ] == sym && board[ 1 ][ 3 ] == sym )
		return true;
	for ( int c = 0; c <= 2; ++c ) {
		if ( board[ 2 ][ c ] == sym && board[ 2 ][ c + 1 ] == sym && board[ 2 ][ c + 2 ] == sym )
			return true;
	}

	return false;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
	return has_three_in_a_row(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
	return ( n_moves == 9 ) && !is_win(player);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	for ( int r = 0; r < 3; ++r ) {
		for ( int c = 0; c < 5; ++c ) {
			if ( is_valid_pyramid_cell(r, c) && board[ r ][ c ] == ' ' ) {
				moves.emplace_back(r, c, symbol);
			}
		}
	}
	return moves;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
	return std::make_unique<PyramidBoard>(*this);
}

SmartAIPlayerPyramid::SmartAIPlayerPyramid(std::string name, char symbol)
	: bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

int SmartAIPlayerPyramid::minimax(PyramidBoard& board, int depth, int alpha, int beta, bool is_maximizing, char ai_sym, char opp_sym) {
	if ( board.has_three_in_a_row(ai_sym) ) return 100 - depth;
	if ( board.has_three_in_a_row(opp_sym) ) return -100 + depth;
	if ( board.get_n_moves() == 9 ) return 0;

	char current_sym = is_maximizing ? ai_sym : opp_sym;
	auto moves = board.get_valid_moves(current_sym);

	if ( is_maximizing ) {
		int max_eval = std::numeric_limits<int>::min();
		for ( const auto& move : moves ) {
			board.update_board(move);
			int eval = minimax(board, depth + 1, alpha, beta, false, ai_sym, opp_sym);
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
			int eval = minimax(board, depth + 1, alpha, beta, true, ai_sym, opp_sym);
			board.undo_move(move);
			min_eval = std::min(min_eval, eval);
			beta = std::min(beta, eval);
			if ( beta <= alpha ) break;
		}
		return min_eval;
	}
}

std::optional<bgf::Move<char>> SmartAIPlayerPyramid::choose_move() {
	const auto* base_board = get_board_ptr();
	if ( !base_board ) return std::nullopt;

	auto cloned_ptr = base_board->clone();
	auto* board = dynamic_cast< PyramidBoard* >( cloned_ptr.get() );
	if ( !board ) return std::nullopt;

	char ai_sym = get_symbol();
	char opp_sym = ( ai_sym == 'X' ) ? 'O' : 'X';

	auto moves = board->get_valid_moves(ai_sym);
	if ( moves.empty() ) return std::nullopt;

	int best_val = std::numeric_limits<int>::min();
	bgf::Move<char> best_move = moves[ 0 ];

	for ( const auto& move : moves ) {
		board->update_board(move);
		int move_val = minimax(*board, 0, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false, ai_sym, opp_sym);
		board->undo_move(move);

		if ( move_val > best_val ) {
			best_val = move_val;
			best_move = move;
		}
	}

	return best_move;
}


PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}

void PyramidConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
	if ( matrix.empty() ) return;

	std::cout << "\n       0   1   2   3   4\n";
	std::cout << "             +---+\n";
	std::cout << " 0           | " << matrix[ 0 ][ 2 ] << " |\n";
	std::cout << "         +---+---+---+\n";
	std::cout << " 1       | " << matrix[ 1 ][ 1 ] << " | " << matrix[ 1 ][ 2 ] << " | " << matrix[ 1 ][ 3 ] << " |\n";
	std::cout << "     +---+---+---+---+---+\n";
	std::cout << " 2   | " << matrix[ 2 ][ 0 ] << " | " << matrix[ 2 ][ 1 ] << " | " << matrix[ 2 ][ 2 ] << " | " << matrix[ 2 ][ 3 ] << " | " << matrix[ 2 ][ 4 ] << " |\n";
	std::cout << "     +---+---+---+---+---+\n\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
	std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
	char symbols[ 2 ] = { 'X', 'O' };

	for ( int i = 0; i < 2; ++i ) {
		std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[ i ] + ")";
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);

		if ( type == bgf::PlayerType::RANDOM ) {
			players[ i ] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[ i ]);
		}
		else if ( type == bgf::PlayerType::AI ) {
			players[ i ] = std::make_shared<SmartAIPlayerPyramid>(name, symbols[ i ]);
		}
		else {
			players[ i ] = std::make_shared<bgf::Player<char>>(name, symbols[ i ], bgf::PlayerType::HUMAN);
		}
	}
	return players;
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
	int r, c;
	std::cout << player.get_name() << " (" << player.get_symbol()
		<< "), enter row and column (e.g., 0 2): ";

	if ( !( std::cin >> r >> c ) ) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return std::nullopt;
	}

	return bgf::Move<char>(r, c, player.get_symbol());
}