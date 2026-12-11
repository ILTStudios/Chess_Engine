#pragma once
#include <cstdint>

using namespace std;

class MoveSet{
    public:
        void init();

        uint64_t knight_moves[64] = {};
        uint64_t king_moves[64] = {};
        uint64_t w_pawn_moves[64] = {};
        uint64_t b_pawn_moves[64] = {};
        uint64_t w_pawn_captures[64] = {};
        uint64_t b_pawn_captures[64] = {};
        uint64_t rook_moves[64] = {};
        uint64_t bishop_moves[64] = {};
        uint64_t queen_moves[64] = {};

    private:
        void init_knight_moves();
        void init_king_moves();
        void init_pawn_moves();
        void init_rook_moves();
        void init_bishop_moves();
};