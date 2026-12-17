#pragma once
#include <vector>

using namespace std;

#include "../chess_game/types.h"
#include "../chess_game/board.h"
#include "../chess_game/validator.h"
#include "../chess_game/game.h"

class Tester{
    public:
        void init(Board& board);
        vector<Move> generate_moves(Board& position);
        uint64_t perft(int depth, Board& position);
        void divide(int depth);
        void run_perft();
    private:
        Board board;
        Validator validator;
        Game game;
};