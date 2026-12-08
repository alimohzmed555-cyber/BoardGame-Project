#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_Game.h"
#include <iostream>
#include <limits>
#include <memory>

void play_xo() {
	auto ui = std::make_shared<XOConsoleUI>();
	auto board = std::make_shared<XOBoard>();
	auto players = ui->setup_players();

	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_numerical() {
	auto board = std::make_shared<NumericalBoard>();
	auto ui = std::make_shared<NumericalConsoleUI>();
	auto players = ui->setup_players();

	bgf::GameEngine<int> game(board, players, ui);
	game.run();
}

void coming_soon(const char* game_name) {
	std::cout << "\n[" << game_name << "] This game will be available soon.\n";
}

int main() {
	while ( true ) {
		std::cout << "\n========================================\n"
			<< "         FCAI Board Games Menu          \n"
			<< "========================================\n"
			<< "1.  SUS\n"
			<< "2.  Four-in-a-row\n"
			<< "3.  5x5 Tic-Tac-Toe\n"
			<< "4.  Word Tic-Tac-Toe\n"
			<< "5.  Misere Tic-Tac-Toe\n"
			<< "6.  Diamond Tic-Tac-Toe\n"
			<< "7.  4x4 Tic-Tac-Toe\n"
			<< "8.  Pyramid Tic-Tac-Toe\n"
			<< "9.  Numerical Tic-Tac-Toe (Available)\n"
			<< "10. Obstacles Tic-Tac-Toe (Available)\n"
			<< "0.  Exit\n"
			<< "Choose a game: ";

		int choice;
		if ( !( std::cin >> choice ) ) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid choice. Try again.\n";
			continue;
		}

		if ( choice == 0 ) break;

		switch ( choice ) {
		case 1:
			coming_soon("SUS");
			break;
		case 2:
			coming_soon("Four-in-a-row");
			break;
		case 3:
			coming_soon("5x5 Tic-Tac-Toe");
			break;
		case 4:
			coming_soon("Word Tic-Tac-Toe");
			break;
		case 5:
			coming_soon("Misere Tic-Tac-Toe");
			break;
		case 6:
			coming_soon("Diamond Tic-Tac-Toe");
			break;
		case 7:
			coming_soon("4x4 Tic-Tac-Toe");
			break;
		case 8:
			coming_soon("Pyramid Tic-Tac-Toe");
			break;
		case 9:
			play_numerical();
			break;
		case 10:
			coming_soon("Group Game 2");
			break;
		default:
			std::cout << "Invalid choice. Try again.\n";
			break;
		}
	}

	return 0;
}