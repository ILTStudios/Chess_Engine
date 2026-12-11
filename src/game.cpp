#include <iostream>

using namespace std;

#include "input.h"
#include "validator.h"
#include "board.h"
#include "game.h"

void Game::init(string FEN){
    board.init(FEN);
    validator.init();
    has_ended = false;
}

void Game::run(){
    while (has_ended == false)
    {
        // display board
        board.display();

        // ask for input
        Move move = input.get_move(board);

        // validate the move
        if(validator.is_valid(move, board)){
            // make the move
            board.make_move(move);
        }

        // if you are in check and do not have legal moves, the game ends due to stalemate
        if(!validator.has_legal_moves(board.side_to_move, board) && validator.is_in_check(board, board.side_to_move)){
            cout << "\n\nThe game has ended due to Checkmate! " << opposite(board.side_to_move) << " has won! \n";
            has_ended = true;
        }

        // if you are not in check but have no moves, the game ends due to stalemate
        if(!validator.has_legal_moves(board.side_to_move, board) && !validator.is_in_check(board, board.side_to_move)){
            cout << "\n\nThe game has ended due to Stalemate! " << opposite(board.side_to_move) << " has won! \n";
            has_ended = true;
        }
    }
}