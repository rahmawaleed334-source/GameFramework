//#include "Numerical_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include"NumericalPlayer.h"
#include"NumericalBoard.h"
#include"NumericalconsuleUI.h"


NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, bool is_even) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
/**/
        switch (type) {
        case bgf::PlayerType::RANDOM:
             return std::make_shared<NumericalPlayer>(name, is_even, bgf::PlayerType::HUMAN);
        

        case bgf::PlayerType::AI:
         return std::make_shared<NumericalPlayer>(name, is_even, bgf::PlayerType::HUMAN);
        

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<NumericalPlayer>(name, is_even, bgf::PlayerType::HUMAN);
        
        }
        };

    return {
        create_player("Player odd", false),
        create_player("Player even", true)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y,num;

    const NumericalPlayer* np= dynamic_cast<const NumericalPlayer* >(&player);

    if( np== nullptr)  return std :: nullopt;

    std::cout << "\n" << player.get_name() << " enter x and y (0 to 9): ";

    for(int n : np ->get_available_numbers()) std:: cout<<n<<" ";
    
    std :: cout<<"\n enter row,col, and num: ";

    while(true){
     if(!(std::cin >> x >> y >>num) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two Numericalbers between 0 and 2: ";
        continue;

    }
    if(!np->is_valid_number(num)){
          std::cout << "Invalid or already used number. Try again: ";
            continue;
        }
         if (player.get_board_ptr() && player.get_board_ptr()->get_cell(x, y) == 0) {
            const_cast<NumericalPlayer*>(np)->use_number(num);
        }
    break;
    }
    return bgf::Move<int>(x, y, num);
}
