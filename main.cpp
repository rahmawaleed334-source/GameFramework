#include<iostream>
#include<memory>
#include"Game4.h"


using namespace std;
int main() {
	auto board = make_shared<XOBoard>();

	auto ui = make_shared<XOConsoleUI>();

	auto players = ui->setup_players();

	bgf::GameEngine<char>game(board, players, ui);

	game.run();

	return 0;
}

