#include "BoardGame_Framework.h"
#include "Numerical_Game.h"
#include "obstcale.h"
#include "TicTacToe4x4.h"
#include "PyramidTicTacToe.h"
#include "SUS.h"
#include "FourInARow.h"
#include "TicTacToe5x5.h"
#include "Word_TicTacToe.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "Memory.h"
#include <iostream>
#include <limits>
#include <memory>

using namespace std;

void play_numerical() {
	auto board = std::make_shared<NumericalBoard>();
	auto ui = std::make_shared<NumericalConsoleUI>();
	auto players = ui->setup_players();

	bgf::GameEngine<int> game(board, players, ui);
	game.run();
}

void play_obstacles() {
	auto board = make_shared<obstaclesBoard>();
	auto ui = make_shared<obstaclesBoardConsoleUI>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void Play_SUS() {
	auto board = make_shared<SUSBoard>();
	auto ui = make_shared<SUSConsoleUI>();
	auto players = ui->setup_players();
	board->set_players_name(players[ 0 ]->get_name(), players[ 1 ]->get_name());

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void Play_FourInARow() {
	auto ui = make_shared<FourInARowConsoleUI>();
	auto board = make_shared<FourInARowBoard>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_4x4() {
	auto board = std::make_shared<Board4x4>();
	auto ui = std::make_shared<ConsoleUI4x4>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_pyramid() {
	auto board = std::make_shared<PyramidBoard>();
	auto ui = std::make_shared<PyramidConsoleUI>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void Play_WordTicTacToe() {
	auto ui = make_shared<WordConsoleUI>();
	auto board = make_shared<WordTicTacToeBoard>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void Play_FivebyFive() {
	auto ui = make_shared<FivebyFiveConsoleUI>();
	auto board = make_shared<FivebyFiveTicTacToe>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}
void play_misere() {
	auto board = std::make_shared<MisereBoard>();
	auto ui = std::make_shared<MisereConsoleUI>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_diamond() {
	auto board = std::make_shared<DiamondBoard>();
	auto ui = std::make_shared<DiamondConsoleUI>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void Play_Memory() {
	auto ui = make_shared<MemoryConsoleUI>();
	auto board = make_shared<MemoryBoard>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}


void coming_soon(const char* game_name) {
	cout << "\n[" << game_name << "] This game will be available soon.\n";
}
int main() {
	while ( true ) {
		cout << "\n========================================\n"
			<< "         FCAI Board Games Menu          \n"
			<< "========================================\n"
			<< "1.  SUS\n"
			<< "2.  Four-in-a-row\n"
			<< "3.  5x5 Tic-Tac-Toe\n"
			<< "4.  Word Tic-Tac-Toe\n"
			<< "5.  Misere Tic-Tac-Toe \n"
			<< "6.  Diamond Tic-Tac-Toe\n"
			<< "7.  4x4 Tic-Tac-Toe\n"
			<< "8.  Pyramid Tic-Tac-Toe\n"
			<< "9.  Numerical Tic-Tac-Toe\n"
			<< "10. Obstacles Tic-Tac-Toe\n"
			<< "11. Memory Tic-Tac-Toe\n"
			<< "0.  Exit\n"
			<< "Choose a game: ";

		int choice;
		if ( !( cin >> choice ) ) {
			cin.clear();
			cin.ignore(std::numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid choice. Try again.\n";
			continue;
		}

		if ( choice == 0 ) break;

		switch ( choice ) {
		case 1:
			Play_SUS();
			break;
		case 2:
			Play_FourInARow();
			break;
		case 3:
			Play_FivebyFive();
			break;
		case 4:
			Play_WordTicTacToe();
			break;
		case 5:
			play_misere();
			break;
		case 6:
			play_diamond();
			break;
		case 7:
			play_4x4();
			break;
		case 8:
			play_pyramid();
			break;
		case 9:
			play_numerical();
			break;
		case 10:
			play_obstacles();
			break;
		case 11:
			Play_Memory();
			break;
		default:
			std::cout << "Invalid choice. Try again.\n";
			break;
		}
	}
	return 0;
}