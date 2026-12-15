#include "FourInARow.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace ::std;

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(ROWS, COLS, blank) {}

int FourInARowBoard::lowest_empty_row(int col) const {
	if ( col < 0 || col >= COLS ) return -1;
	for ( int r = ROWS - 1; r >= 0; --r ) {
		if ( board[ r ][ col ] == blank ) {
			return r;
		}
	}
	return -1;										//column is full
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
	int col = move.get_y();
	char sym = toupper(move.get_symbol());

	if ( col < 0 || col >= COLS ) return false;
	if ( sym != 'X' && sym != 'O' ) return false;

	int row = lowest_empty_row(col);
	if ( row == -1 ) return false;

	board[ row ][ col ] = sym;
	n_moves++;
	return true;
}

bool FourInARowBoard::has_four_in_a_row(char sym) const {
	for ( int r = 0; r < ROWS; ++r ) {
		for ( int c = 0; c <= COLS - 4; ++c ) {
			if ( board[ r ][ c ] == sym && board[ r ][ c + 1 ] == sym &&
				board[ r ][ c + 2 ] == sym && board[ r ][ c + 3 ] == sym ) {
				return true;
			}
		}
	}
	
	for ( int r = 0; r <= ROWS - 4; ++r ) {
		for ( int c = 0; c < COLS; ++c ) {
			if ( board[ r ][ c ] == sym && board[ r + 1 ][ c ] == sym &&
				board[ r + 2 ][ c ] == sym && board[ r + 3 ][ c ] == sym ) {
				return true;
			}
		}
	}

	for ( int r = 0; r <= ROWS - 4; ++r ) {
		for ( int c = 0; c <= COLS - 4; ++c ) {
			if ( board[ r ][ c ] == sym && board[ r + 1 ][ c + 1 ] == sym &&
				board[ r + 2 ][ c + 2 ] == sym && board[ r + 3 ][ c + 3 ] == sym ) {
				return true;
			}
		}
	}

	for ( int r = 3; r < ROWS; ++r ) {
		for ( int c = 0; c <= COLS - 4; ++c ) {
			if ( board[ r ][ c ] == sym && board[ r - 1 ][ c + 1 ] == sym &&
				board[ r - 2 ][ c + 2 ] == sym && board[ r - 3 ][ c + 3 ] == sym ) {
				return true;
			}
		}
	}

	return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
	char sym = toupper(player.get_symbol());
	return has_four_in_a_row(sym);
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
	return n_moves >= ROWS * COLS && !is_win(player);
}

vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
	vector<bgf::Move<char>> moves;
	char sym = static_cast< char >( toupper(static_cast< unsigned char >( symbol )) );

	for ( int c = 0; c < COLS; ++c ) {
		int r = lowest_empty_row(c);
		if ( r != -1 ) {
			moves.emplace_back(r, c, sym);
		}
	}
	return moves;
}

unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
	return make_unique<FourInARowBoard>(*this);
}

FourInARowSmartAIPlayer::FourInARowSmartAIPlayer(string name, char symbol) : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {}

char FourInARowSmartAIPlayer::opponent_symbol() const {
	char sym = toupper(this->symbol);
	return ( sym == 'X' ) ? 'O' : 'X';
}

int FourInARowSmartAIPlayer::evaluate_board(const FourInARowBoard& board, char ai_sym, char opp_sym, int depth) const {
	bgf::Player<char> ai_probe("AI", ai_sym, bgf::PlayerType::AI);
	bgf::Player<char> opp_probe("Opp", opp_sym, bgf::PlayerType::HUMAN);

	if ( board.is_win(ai_probe) ) return 10000 - depth;
	if ( board.is_win(opp_probe) ) return -10000 + depth;
	if ( board.is_draw(ai_probe) ) return 0;

	int score = 0;
	int center_col = board.get_columns() / 2;
	for ( int r = 0; r < board.get_rows(); ++r ) {
		if ( board.get_cell(r, center_col) == ai_sym ) score += 3;
		else if ( board.get_cell(r, center_col) == opp_sym ) score -= 3;
	}

	return score;
}

int FourInARowSmartAIPlayer::minimax(FourInARowBoard& sim_board, int depth, int max_depth, bool is_maximizing, int alpha, int beta) const {
	char ai_sym = toupper(this->symbol);
	char opp_sym = opponent_symbol();

	bgf::Player<char> ai_probe("AI", ai_sym, bgf::PlayerType::AI);
	bgf::Player<char> opp_probe("Opp", opp_sym, bgf::PlayerType::HUMAN);

	if ( depth == max_depth || sim_board.is_win(ai_probe) ||
		sim_board.is_win(opp_probe) || sim_board.is_draw(ai_probe) ) {
		return evaluate_board(sim_board, ai_sym, opp_sym, depth);
	}

	if ( is_maximizing ) {
		int best_score = numeric_limits<int>::min();
		for ( const auto& move : sim_board.get_valid_moves(ai_sym) ) {
			unique_ptr<bgf::Board<char>> next_ptr = sim_board.clone();
			auto* next_board = static_cast< FourInARowBoard* >( next_ptr.get() );
			next_board->update_board(move);

			int val = minimax(*next_board, depth + 1, max_depth, false, alpha, beta);
			best_score = max(best_score, val);
			alpha = max(alpha, best_score);
			if ( beta <= alpha ) break;
		}
		return best_score;
	}

	else {
		int best_score = numeric_limits<int>::max();
		for ( const auto& move : sim_board.get_valid_moves(opp_sym) ) {
			unique_ptr<bgf::Board<char>> next_ptr = sim_board.clone();
			auto* next_board = static_cast< FourInARowBoard* >( next_ptr.get() );
			next_board->update_board(move);

			int val = minimax(*next_board, depth + 1, max_depth, true, alpha, beta);
			best_score = min(best_score, val);
			beta = min(beta, best_score);
			if ( beta <= alpha ) break;
		}
		return best_score;
	}
}

optional<bgf::Move<char>> FourInARowSmartAIPlayer::choose_move() {
	const bgf::Board<char>* b = this->get_board_ptr();
	if ( !b ) return nullopt;

	const auto* four_board = dynamic_cast< const FourInARowBoard* >( b );
	if ( !four_board ) return nullopt;

	char ai_sym = toupper(this->symbol);
	vector<bgf::Move<char>> candidates = four_board->get_valid_moves(ai_sym);
	if ( candidates.empty() ) return nullopt;

	int max_depth = 6;
	int best_score = numeric_limits<int>::min();
	optional<bgf::Move<char>> best_move = candidates[ 0 ];

	for ( const auto& move : candidates ) {
		unique_ptr<bgf::Board<char>> sim_ptr = four_board->clone();
		auto* sim_board = static_cast< FourInARowBoard* >( sim_ptr.get() );
		sim_board->update_board(move);

		int score = minimax(*sim_board, 0, max_depth, false,
			numeric_limits<int>::min(), numeric_limits<int>::max());

		if ( score > best_score ) {
			best_score = score;
			best_move = move;
		}
	}

	return best_move;
}

FourInARowConsoleUI::FourInARowConsoleUI() : bgf::ConsoleUI<char>(7) {}

array<shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
	cout << "\n--- Four-in-a-row Rules ---\n"
		<< "Players take turns dropping 'X' or 'O' into a 6x7 grid.\n"
		<< "A piece lands in the lowest empty cell of the chosen column.\n"
		<< "First to align 4 marks horizontally, vertically, or diagonally wins!\n\n";

	auto create_player = [ this ] (const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
		string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);

		if ( type == bgf::PlayerType::RANDOM ) {
			return make_shared<bgf::RandomPlayer<char>>(name, symbol);
		}
		else if ( type == bgf::PlayerType::AI ) {
			return make_shared<FourInARowSmartAIPlayer>(name, symbol);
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

optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
	int col;
	char sym = toupper(player.get_symbol());
	cout << "\n" << player.get_name() << " (" << sym
		<< "), enter column (0 to 6): ";

	while ( !( cin >> col ) || col < 0 || col > 6 ) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid input. Please enter a column between 0 and 6: ";
	}

	return bgf::Move<char>(0, col, sym);
}