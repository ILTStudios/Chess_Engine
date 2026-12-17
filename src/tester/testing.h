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
        void divide(int depth);
        vector<Move> generate_moves();
        uint64_t perft(int depth);

        void run_perft();
    private:
        Board board;
        Validator validator;
        Game game;
};