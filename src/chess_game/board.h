#pragma once
#include <cstdint>

using namespace std;

#include "types.h"

class Board{
    public:
        // initialises the board
        void init(string FEN);
        //

        // displays the board in terminal 
        // maybe add a proper GUI too?
        void display();
        //

        // make a move, remove, and add pieces
        void remove_piece(Color color, PieceType type, int square);
        void add_piece(Color color, PieceType type, int square);
        void make_move(Move move);
        //

        // all getter functions
        PieceType get_piece_type(int square) const;
        Color get_piece_color(int square) const;
        uint64_t get_bitboard(Color color, PieceType type) const;
        uint64_t get_occupancy(Color color);
        //

        // extra stuff
        Color side_to_move;
        uint8_t casteling_rights = 0b1111;
        int enpassant_square = -1;
        int halfmove_clock = 0;
        int fullmove_number = 0;
        //

    private:
        uint64_t pieces[2][6] = {};
        uint64_t occupancy[2] = {};

        uint64_t& bitboard(Color color, PieceType type);
        const uint64_t& bitboard(Color color, PieceType type) const;
        
        void update_occupancy();
};