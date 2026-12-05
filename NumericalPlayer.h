#pragma once
#include"BoardGame_Framework.h"
class NumericalPlayer : public bgf::Player<int> {
private:
    bool is_even;
    std::vector<int>available_numbers;

public:
    NumericalPlayer(std::string name,bool is_even,bgf::PlayerType type);
    bool is_valid_number(int number) const;
    void use_number(int number);
    std::vector<int>get_available_numbers() const;
};