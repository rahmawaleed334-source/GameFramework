#include"NumericalPlayer.h"
#include<algorithm>

NumericalPlayer::NumericalPlayer(std::string name,bool is_even,bgf::PlayerType type):bgf::Player<int>(name,is_even ? 2 : 1,type) {
    if(is_even){
        available_numbers={2,4,6,8};
    }
    else{
        available_numbers={1,3,5,7,9};
    }
}
bool NumericalPlayer::is_valid_number(int number) const {
    for (int i = 0; i < available_numbers.size(); i++) {
        if (available_numbers[i] == number) {
            return true;
        }
    }

    return false;
}

void NumericalPlayer::use_number(int number) {
    for (int i = 0; i < available_numbers.size(); i++) {
        if (available_numbers[i] == number) {
            available_numbers.erase(available_numbers.begin() + i);
            break;
        }
    }
}

std::vector<int> NumericalPlayer::get_available_numbers() const {
    return available_numbers;
}