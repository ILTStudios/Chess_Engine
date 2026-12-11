#include <cstdint>

using namespace std;

#include "moveset.h"

void MoveSet::init(){
    init_knight_moves();
    init_king_moves();
    init_pawn_moves();
    init_rook_moves();
    init_bishop_moves();

    for (int square = 0; square < 64; square += 1)
    {
        queen_moves[square] = (rook_moves[square] | bishop_moves[square]);
    }
}

void MoveSet::init_knight_moves(){
    int rank_offsets[] = { 2,  1, -1, -2, -2, -1,  1,  2 };
    int file_offsets[] = { 1,  2,  2,  1, -1, -2, -2, -1 };

    for(int square = 0; square < 64; square += 1){
        int rank = square / 8;
        int file = square % 8;

        uint64_t moves = 0;

        for(int i = 0; i < 8; i += 1){
            int new_rank = rank + rank_offsets[i];
            int new_file = file + file_offsets[i];

            if(new_rank >= 0 && new_rank < 8  && new_file >= 0 && new_file < 8){
                int target_square = (new_rank * 8) + new_file;
                moves |= (1ULL << target_square);
            }
        }
        knight_moves[square] = moves;
    }
}
void MoveSet::init_king_moves(){
    int rank_offsets[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int file_offsets[] = {-1, 0, 1, -1, 1, -1, 0, 1};

    for(int square = 0; square < 64; square += 1){
        int rank = square / 8;
        int file = square % 8;

        uint64_t moves = 0;

        for(int i = 0; i < 8; i += 1){
            int new_rank = rank + rank_offsets[i];
            int new_file = file + file_offsets[i];

            if(new_rank >= 0 && new_rank < 8 && new_file >= 0 && new_file < 8){
                int target_square = (new_rank * 8) + new_file;
                moves |= (1ULL << target_square);
            }
        }

        king_moves[square] = moves;
    }
}
void MoveSet::init_pawn_moves(){
    for(int square = 0; square < 64; square += 1){
        uint64_t current_square = (1ULL << square);

        uint64_t w_moves = 0;
        uint64_t w_captures = 0;

        uint64_t b_moves = 0;
        uint64_t b_captures = 0;

        if(square >= 8 && square < 16){
            w_moves |= (current_square << 16);
        }
        if(square >= 48 && square < 56){
            b_moves |= (current_square >> 16);
        }

        w_moves |= (current_square << 8);
        w_captures |= (current_square & 0xFEFEFEFEFEFEFEFEULL) << 7;
        w_captures |= (current_square & 0x7F7F7F7F7F7F7F7FULL) << 9;
        w_pawn_captures[square] = w_captures;
        w_pawn_moves[square] = w_moves;

        b_moves |= (current_square >> 8);
        b_captures |= (current_square & 0xFEFEFEFEFEFEFEFEULL) >> 9;
        b_captures |= (current_square & 0x7F7F7F7F7F7F7F7FULL) >> 7;
        b_pawn_captures[square] = b_captures;
        b_pawn_moves[square] = b_moves;
    }
}
void MoveSet::init_rook_moves(){
    int rank_offsets[] = {1, -1, 0, 0};
    int file_offsets[] = {0, 0, 1, -1};

    for (int square = 0; square < 64; square += 1){
        int rank = square / 8;
        int file = square % 8;

        uint64_t masks = 0;

        for(int i = 0; i < 4; i += 1){
            int new_rank = rank + rank_offsets[i];
            int new_file = file + file_offsets[i];
            while (new_rank >= 0 && new_rank < 8 && new_file >= 0 && new_file < 8) {
                masks |= (1ULL << (new_rank * 8 + new_file));
                
                new_rank += rank_offsets[i];
                new_file += file_offsets[i];
            }
        }
        rook_moves[square] = masks;
    }
}
void MoveSet::init_bishop_moves(){
    int rank_offsets[] = {1, 1, -1, -1};
    int file_offsets[] = {1, -1, 1, -1};

    for(int square = 0; square < 64; square += 1){
        int rank = square / 8;
        int file = square % 8;

        uint64_t masks = 0;

        for(int i = 0; i < 4; i += 1){
            int new_rank = rank + rank_offsets[i];
            int new_file = file + file_offsets[i];

            while(new_rank >= 0 && new_rank < 8 && new_file >= 0 && new_file < 8){
                masks |= (1ULL << (new_rank * 8 + new_file));
                new_rank += rank_offsets[i];
                new_file += file_offsets[i];
            }
        }
        bishop_moves[square] = masks;
    }
}