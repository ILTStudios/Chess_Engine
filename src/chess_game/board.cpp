#include <iostream>
#include <sstream>

using namespace std;

#include "board.h"
#include "types.h"

// getter functions
PieceType Board::get_piece_type(int square) const{
    uint64_t mask = 1ULL << square;
    
    for (int type = 0; type < NUM_PIECE_TYPES; type++) {
        if (pieces[0][type] & mask || pieces[1][type] & mask) {
            return static_cast<PieceType>(type);
        }
    }

    return PieceType::None;
}
Color Board::get_piece_color(int square) const{
    uint64_t mask = 1ULL << square;

    for (int color = 0; color < 2; color++) {
        if (occupancy[color] & mask) {
            return static_cast<Color>(color);
        }
    }

    return Color::NA; 
}
uint64_t Board::get_bitboard(Color color, PieceType type) const{
    return pieces[color][type];
}
uint64_t Board::get_occupancy(Color color){
    return occupancy[color];
}
//

// inits a board depending on what FEN you put in
void Board::init(string FEN){
    // reset everything to 0 and empty lists
    memset(pieces, 0, sizeof(pieces));
    memset(occupancy, 0, sizeof(occupancy));
    enpassant_square = -1; halfmove_clock = 0; fullmove_number = 0;
    casteling_rights = 0; side_to_move = Color::White;
    //

    // if FEN is std, set to a std FEN
    if(FEN == "std"){
        FEN = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    }
    //

    // decompose the FEN string
    string placement, turn, castle_rights, enpassant, halfmove, fullmove;
    stringstream ss(FEN);
    ss >> placement >> turn >> castle_rights >> enpassant >> halfmove >> fullmove;
    //

    // deal with the clocks first
    halfmove_clock = stoi(halfmove); fullmove_number = stoi(fullmove);
    //

    // enpassant square
    if(enpassant != "-"){
        int file = enpassant[0] - 'a';
        int rank = enpassant[1] - '1';

        enpassant_square = rank * 8 + file;
    }
    //

    // castle rights
    for(char c : castle_rights){
        switch (c)
        {
            case 'K': casteling_rights |= WHITE_KINGSIDE; break;
            case 'Q': casteling_rights |= WHITE_QUEENSIDE; break;
            case 'k': casteling_rights |= BLACK_KINGSIDE; break;
            case 'q': casteling_rights |= BLACK_QUEENSIDE; break;
        }
    }
    //

    // turn
    side_to_move = (turn == "w") ? Color::White : Color::Black;
    //

    // placement
    int rank = 0; int file = 0;
    for(char c : placement){
        // go to the next rank
        if(c == '/'){
            rank += 1; file = 0; 
            continue;
        }
        //

        // if 
        if(isdigit(static_cast<unsigned char>(c))){
            file += c - '0';
            continue;
        }
        //

        // placement of all the pieces
        Color color = isupper(static_cast<unsigned char>(c)) ? Color::White : Color::Black; 
        size_t type = PIECE_LETTERS.find(static_cast<unsigned char>(tolower(static_cast<unsigned char>(c)))); 

        if(type == string::npos) continue;

        int square = (7 - rank) * 8 + file;

        bitboard(color, static_cast<PieceType>(type)) |= (1ULL << square);

        file += 1;
        // 
    }
    //

    update_occupancy();
}

// displays the board
void Board::display(){
    for (int rank = 7; rank >= 0; rank -= 1)
    {
        cout << (rank + 1) << " ";

        for(int file = 0; file < 8; file += 1)
        {
            int square = (rank * 8) + file;
            PieceType type = get_piece_type(square);

            if (type == PieceType::None)
            {
                cout << ".";
            }
            
            char piece = PIECE_LETTERS[type];
            Color color = get_piece_color(square);

            if(color == Color::White){
                cout << static_cast<char>(toupper(piece));
            }
            else{
                cout << piece;
            }

            cout << " ";
        }
        cout << endl;
    }
    cout << "  A B C D E F G H\n\n";    
}

// all change piece functions
void Board::remove_piece(Color color, PieceType type, int square){
    pieces[color][type] &= ~(1ULL << square);
    occupancy[color] &= ~(1ULL << square);
}
void Board::add_piece(Color color, PieceType type, int square){
    pieces[color][type] |= (1ULL << square);
    occupancy[color] |= (1ULL << square);
}
void Board::make_move(Move move){
    enpassant_square = -1; // will it remember the last enpassant? pffft dk
    Color ally = side_to_move;
    Color opponent = opposite(ally);
    PieceType moving_piece = get_piece_type(move.from);

    // kill casteling rights if moving a King or a Rook
    if(moving_piece == PieceType::King){
        if(ally == Color::White){
            casteling_rights &= ~(WHITE_KINGSIDE | WHITE_QUEENSIDE);
        }
        else{
            casteling_rights &= ~(BLACK_KINGSIDE | BLACK_QUEENSIDE);
        }
    }
    if(moving_piece == PieceType::Rook){
        if(move.from == 0 && ally == Color::White){
            casteling_rights &= ~(WHITE_QUEENSIDE);
        }
        else if(move.from == 7 && ally == Color::White){
            casteling_rights &= ~(WHITE_KINGSIDE);
        }
        else if(move.from == 56 && ally == Color::Black){
            casteling_rights &= ~(BLACK_QUEENSIDE);
        }
        else if(move.from == 63 && ally == Color::Black){
            casteling_rights &= ~(BLACK_KINGSIDE);
        }
    }
    //

    // removes the move.from piece
    remove_piece(ally, moving_piece, move.from);
    
    switch (move.type)
    {
        case MoveType::Normal:{
            add_piece(ally, moving_piece, move.to);
            break;
        }

        case MoveType::DoublePush:{
            add_piece(ally, moving_piece, move.to);
            enpassant_square = (move.from + move.to) / 2;
            break;
        }

        case MoveType::Capture:{
            // if a rook is captured, delete corresponding castle rights
            if(get_piece_type(move.to) == PieceType::Rook){
                if(move.to == 0 && ally == Color::Black){
                    casteling_rights &= ~(WHITE_QUEENSIDE);
                }
                else if(move.to == 7 && ally == Color::Black){
                    casteling_rights &= ~(WHITE_KINGSIDE);
                }
                else if(move.to == 56 && ally == Color::White){
                    casteling_rights &= ~(BLACK_QUEENSIDE);
                }
                else if(move.to == 63 && ally == Color::White){
                    casteling_rights &= ~(BLACK_KINGSIDE);
                }
            }
            //
            
            remove_piece(opponent, get_piece_type(move.to), move.to);
            add_piece(ally, moving_piece, move.to);
            break;
        }

        case MoveType::EnPassant:{
            int captured_square = (ally == Color::White) ? move.to - 8 : move.to + 8;

            remove_piece(opponent, PieceType::Pawn, captured_square);
            add_piece(ally, PieceType::Pawn, move.to);
            break;
        }

        case MoveType::KingSideCastle:{
            int rook_from = (ally == Color::White) ? 7 : 63;
            int rook_to   = (ally == Color::White) ? 5 : 61;

            remove_piece(ally, PieceType::Rook, rook_from);
            add_piece(ally, PieceType::Rook, rook_to);
            add_piece(ally, PieceType::King, move.to);
            break;
        }

        case MoveType::QueenSideCastle:{
            int rook_from = (ally == Color::White) ? 0 : 56;
            int rook_to   = (ally == Color::White) ? 3 : 59;

            remove_piece(ally, PieceType::Rook, rook_from);
            add_piece(ally, PieceType::Rook, rook_to);
            add_piece(ally, PieceType::King, move.to);
            break;
        }

        case MoveType::Promotion:{
            add_piece(ally, move.promotion, move.to);
            break;}

        case MoveType::PromotionCapture:{
            // if rook is captured, delete corresponding castle rights
            if(get_piece_type(move.to) == PieceType::Rook){
                if(move.to == 0 && ally == Color::Black){
                    casteling_rights &= ~(WHITE_QUEENSIDE);
                }
                else if(move.to == 7 && ally == Color::Black){
                    casteling_rights &= ~(WHITE_KINGSIDE);
                }
                else if(move.to == 56 && ally == Color::White){
                    casteling_rights &= ~(BLACK_QUEENSIDE);
                }
                else if(move.to == 63 && ally == Color::White){
                    casteling_rights &= ~(BLACK_KINGSIDE);
                }
            }
            //
            
            remove_piece(opponent, get_piece_type(move.to), move.to);
            add_piece(ally, move.promotion, move.to);
            break;
        }
    }

    side_to_move = opposite(side_to_move);
}
//

// bitboard helper function
uint64_t& Board::bitboard(Color color, PieceType type) {
    return pieces[color][type];
}

// updates the occupancy
void Board::update_occupancy() {

    occupancy[Color::White] = 0;
    occupancy[Color::Black] = 0;

    for (int color = 0; color < 2; color++) {
        for (int type = 0; type < NUM_PIECE_TYPES; type++) {
            occupancy[color] |= pieces[color][type];
        }
    }
}