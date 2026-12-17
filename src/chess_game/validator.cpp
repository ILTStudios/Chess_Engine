#include <cstdint>
#include <iostream>

using namespace std;

#include "types.h"
#include "moveset.h"
#include "validator.h"
#include "board.h"

// initialises validator by setting up all the movesets
void Validator::init(){
    moveset.init();
}

// tells us what type of move we are dealing with here
MoveType Validator::init_move_type(Move move, Board& board){
    PieceType type = board.get_piece_type(move.from);
    bool is_capture = board.get_piece_color(move.to) == opposite(board.side_to_move);
    bool is_promotion = (type == PieceType::Pawn) &&
                        ((board.side_to_move == Color::White && move.to > 55) 
                      || (board.side_to_move == Color::Black && move.to < 8));


    // casteling
    if(type == PieceType::King){
        if(abs(move.to - move.from) == 2){
            return(move.to > move.from) ? MoveType::KingSideCastle : MoveType::QueenSideCastle;
        }
    }

    // en Passant
    if(type == PieceType::Pawn && move.to == board.enpassant_square){
        return MoveType::EnPassant;
    }

    // promotions
    if(is_promotion){
        return (is_capture) ? MoveType::PromotionCapture : MoveType::Promotion;
    }

    // double push 
    if(type == PieceType::Pawn && abs(move.to - move.from) == 16){
        return MoveType::DoublePush;
    }

    // normal capture
    if(is_capture){
        return MoveType::Capture;
    }

    // normal push
    return MoveType::Normal;
}

// we find out where we want to be heading, the direction N S E W NS NE SW SE
// we then step in that direction and check if the piece is occupied, and we keep checking
// until we reach current_file, if there is no piece *till* then. the move is valid
bool is_path_clear(Move& move, Board& board){
    int from_rank = move.from / 8, from_file = move.from % 8, to_rank = move.to / 8, to_file = move.to % 8;
    int rank_diff = to_rank - from_rank, file_diff = to_file - from_file;
    int rank_step = (rank_diff > 0) - (rank_diff < 0), file_step = (file_diff > 0) - (file_diff < 0);
    int current_rank = from_rank + rank_step, current_file = from_file + file_step;
    
    uint64_t occupied = board.get_occupancy(Color::White) | board.get_occupancy(Color::Black);

    while(current_rank != to_rank || current_file != to_file){
        int square = current_rank * 8 + current_file;

        if(occupied & (1ULL << square)){
            // cout << "\n\nPath is not clear! Try again: \n";
            return false;
        }; 

        current_rank += rank_step;
        current_file += file_step;
    }
    return true;
}

// gets all the attacker pieces and loops over them, removing most significant
// bit each time. we then make a move on a temp board and according to each
// type of piece, we figure out whether the square is attacked or not
bool Validator::is_square_attacked(Board& board, Color color, int target){
    Color attacker = opposite(color);
    uint64_t pieces = board.get_occupancy(attacker);

    while(pieces){
        int square = __builtin_ctzll(pieces);
        pieces &= pieces - 1;

        PieceType type = board.get_piece_type(square);
        Move temp_move;
        temp_move.from = square;
        temp_move.to = target;

        switch(type){
            case PieceType::Pawn:{
                uint64_t attacks = (opposite(color) == Color::White) ? moveset.w_pawn_captures[square] : moveset.b_pawn_captures[square];
                if(attacks & (1ULL << target)) return true;
                break;
            }

            case PieceType::Knight:
                if(moveset.knight_moves[square] & (1ULL << target)) return true;
                break;

            case PieceType::Bishop:
                if((moveset.bishop_moves[square] & (1ULL << target))
                && is_path_clear(temp_move, board)) return true;
                break;

            case PieceType::Rook:
                if((moveset.rook_moves[square] & (1ULL << target))
                && is_path_clear(temp_move, board)) return true;
                break;
            
            case PieceType::Queen:
                if((moveset.queen_moves[square] & (1ULL << target))
                && is_path_clear(temp_move, board)) return true;
                break;
            
            case PieceType::King:
                if(moveset.king_moves[square] & (1ULL << target)) return true;
                break;

            case PieceType::None:
                break;
        }
    }

    return false;
}

// checks whether the king is in check by looping over all 64 squares
// and having conditions for each type of piece
bool Validator::is_in_check(Board& board, Color color){
    uint64_t king = board.get_bitboard(color, PieceType::King);

    if(king == 0) return false;

    int king_square = __builtin_ctzll(king);

    // if square is under attack, we say that the king is in check
    if(is_square_attacked(board, color, king_square)) return true;

    // else we are fine
    return false;
}

// quick check to see if the board has any moves left
// used for checkmate and stalemate checking
bool Validator::has_legal_moves(Color color, Board& board){    
    // first we are going to loop over all the color's pieces
    uint64_t pieces = board.get_occupancy(color);

    while(pieces){
        // we are checking the most significant bit (piece) first
        int from = __builtin_ctzll(pieces);

        // we then set to check next piece
        pieces &= pieces - 1;

        for (int square = 0; square < 64; square += 1)
        {
            Move candidate;
            candidate.from = from;
            candidate.to = square;
            if(is_valid(candidate, board)){
                return true;
            }  
        }
        
    }

    return false;
}

// main public function used in game.cpp to gauge whether a move is valid or not
bool Validator::is_valid(Move& move, Board& board){
    // is that your piece?
        // Note, if there is an empty space, it uses Color::NA to make sure
        // we don't add ghost pieces bit finnicky but whatever
    if(board.side_to_move != board.get_piece_color(move.from)){
        // cout << "\n\nThat is not your piece! Try again: \n";
        return false;
    }
    //

    // is your piece there?
    if((board.get_occupancy(board.side_to_move) & (1ULL << move.to)) != 0){
        // cout << "\n\nThere is an ally piece on that square! Try again: \n";
        return false;
    }
    //
    
    // we check for psuedo legal moves here
    // basically just seeing whether that move is possible or not
    uint64_t occupied = board.get_occupancy(Color::White) | board.get_occupancy(Color::Black);
    switch(board.get_piece_type(move.from)){
        case PieceType::Pawn:{
            uint64_t enemy_pieces = board.get_occupancy(opposite(board.side_to_move));
            uint64_t pawn_moves = (board.side_to_move == Color::White) ? moveset.w_pawn_moves[move.from] : moveset.b_pawn_moves[move.from];
            uint64_t pawn_captures = (board.side_to_move == Color::White) ? moveset.w_pawn_captures[move.from] : moveset.b_pawn_captures[move.from];
            
            // if we are not capturing a piece
            if(pawn_moves & (1ULL << move.to)){
                // we can not push / double push a pawn into an occupied square
                if(occupied & (1ULL << move.to)){
                    // cout << "\n\nThere is an enemy piece there! Try again: \n";
                    return false;
                }
                // if we are doing a double push, the path must be clear
                if(abs(move.to - move.from) == 16 && !is_path_clear(move, board)){
                    // cout << "\n\nThe path isn't clear! Try again: \n";
                    return false; 
                }
            }
            // if we are capturing a piece
            else if(pawn_captures & (1ULL << move.to)){
                // we can not capture empty squares, or ally pieces
                if(!(enemy_pieces & (1ULL << move.to))){
                    // if we move into an empty square, only reason can be an en passant
                    // that square must be an en passant square
                    if(move.to != board.enpassant_square){
                        // cout << "\n\nThat is not a valid Enpassant square! Try again: \n";
                        return false;
                    }
                }
            }
            
            // above only check for if pawn moves into a typical pawn attack square
            // anything else is forbidden
            else {
                // cout << "\n\nInvalid Pawn move! Try again: \n";
                return false;
            }
            break;
        }

        case PieceType::Knight:
            if((moveset.knight_moves[move.from] & (1ULL << move.to)) == 0){
                // cout << "\n\nInvalid Knight Move! Try again: \n";
                return false;
            };
            break;

        case PieceType::Bishop:
            if((moveset.bishop_moves[move.from] & (1ULL << move.to)) == 0 || !is_path_clear(move, board)){
                // cout << "\n\nInvalid Bishop Move! Try again: \n";
                return false;
            }
            break;

        case PieceType::Rook:
            if((moveset.rook_moves[move.from] & (1ULL << move.to)) == 0 || !is_path_clear(move, board)){
                // cout << "\n\nInvalid Rook Move! Try again: \n";
                return false;
            }
            break;

        case PieceType::Queen:
            if((moveset.queen_moves[move.from] & (1ULL << move.to)) == 0 || !is_path_clear(move, board)){
                // cout << "\n\nInvalid Queen Move! Try again: \n";
                return false;
            }
            break;

        case PieceType::King:{
            // make a castle struct and populate it
            Castle_Info castle{};
            bool is_castle = false;
            int side = board.side_to_move == Color::White ? 0 : 1;

            if(move.from == (side == 0 ? 4 : 60)){
                if(move.to == move.from + 2){
                    castle = CASTELING_INFO[side][0];
                    is_castle = true;
                }
                if(move.to == move.from - 2){
                    castle = CASTELING_INFO[side][1];
                    is_castle = true;
                }
            }
            //

            // if we castle we go through all requirements
            if(is_castle){
                // casteling checks
                // Do we have castling rights?
                if(!(board.casteling_rights & castle.required_right)){
                    // cout << "\n\nYou do not have the required castleing right! Try again: \n";
                    return false;
                }

                // Are the required squares empty?
                if(occupied & castle.required_empty){
                    // cout << "\n\nYou can not castle through occupied squares! Try again: \n";
                    return false;
                }

                // Is the king currently in check?
                if(is_in_check(board, board.side_to_move)){
                    // cout << "\n\nThe king is in check! Try again: \n";
                    return false;
                }

                // Is the king passing through an attacked square?
                if(is_square_attacked(board, board.side_to_move, castle.king_middle)){
                    // cout << "\n\nYou can not castle through attacked squares! Try again: \n";
                    return false;
                }

                // Is the king's destination attacked?
                if(is_square_attacked(board, board.side_to_move, castle.king_end)){
                    // cout << "\n\nThe castle destination square is under attack! Try again: \n";
                    return false;
                }
            }
            
            // else we just check if that king can move to that square or not
            if(!is_castle && !(moveset.king_moves[move.from] & (1ULL << move.to))){
                // cout << "\n\nInvalid King Move! Try again: \n";
                return false;
            }
            break;
        }
    };
    //  

    // make a temp board, make the move, and check if that move leaves you in check
        // this validates our legal move requirement
    Board temp_board = board;
    Move temp_move = move;

        // we figure out what kind of move it is so that we can make the move on the temp board
    temp_move.type = init_move_type(temp_move, board);

    temp_board.make_move(temp_move);

    if(is_in_check(temp_board, board.side_to_move)){
        // cout << "\n\nThat leaves you in check! Try again: \n";
        return false;
    }
    //

    // if we have made it this far, that means both psuedo and real legal move requirements
    // have been passed, so we can now set the actual move.type, and let game.cpp 
    // initiate a board.make_move() function
    move.type = temp_move.type;

    return true;
}