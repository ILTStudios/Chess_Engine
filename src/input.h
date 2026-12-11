#pragma once
#include <cstdint>

using namespace std;

#include "types.h"

class Board;

class Input{
    public:
        Move get_move(const Board& board);
    private:
        bool is_valid_format(const string& input);
        Move parse_move(const string& input);
};