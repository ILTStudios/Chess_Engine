#pragma once
#include <cstdint>

using namespace std;

#include "types.h"
#include "moveset.h"

class Board;

class Validator{
    public:
        MoveType init_move_type(Move move, Board& board); 
        bool is_valid(Move& move, Board& board);
        bool is_in_check(Board& board, Color color);
        bool has_legal_moves(Color color, Board& board);
        void init();
    private:
        MoveSet moveset;
        bool is_square_attacked(Board& board, Color color, int target);
};