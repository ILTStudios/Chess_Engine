#include <iostream>
#include <chrono>
#include <sstream>
#include <string>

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

int g_square_from_input(char file, char rank) {
    return (rank - '1') * 8 + (file - 'a');
}

void Game::load(string moves){
    
    string uci;
    stringstream ss(moves);

    while (ss >> uci) {

        // Display current position
        board.display();

        // Parse UCI move
        Move move;
        move.from = g_square_from_input(uci[0], uci[1]);
        move.to = g_square_from_input(uci[2], uci[3]);
        if (uci.length() == 5) {
            switch (uci[4]) {
                case 'q':
                    move.promotion = PieceType::Queen;
                    break;

                case 'r':
                    move.promotion = PieceType::Rook;
                    break;

                case 'b':
                    move.promotion = PieceType::Bishop;
                    break;

                case 'n':
                    move.promotion = PieceType::Knight;
                    break;
            }
        }

        // Validate move
        if (!validator.is_valid(move, board)) {
            cout << "Invalid UCI move: " << uci << endl;
            return;
        }

        // Make move
        board.make_move(move);

        // Check for game termination
        if (!validator.has_legal_moves(board.side_to_move, board)) {

            if (validator.is_in_check(board, board.side_to_move)) {
                cout << "Checkmate!" << endl;
            }
            else {
                cout << "Stalemate!" << endl;
            }

            has_ended = true;
            return;
        }
    }

    board.display();
}