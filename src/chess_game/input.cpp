#include <iostream>

#include "input.h"
#include "board.h"
#include "types.h"

using namespace std;

// gets a move from the terminal
Move Input::get_move(const Board& board){
    string input;

    while(true){
        cout << "Player " << (board.side_to_move == Color::White ? "White" : "Black") << ", Enter your Move: ";
        cin >> input;

        if(!is_valid_format(input)){
            cout << "Invalid Input Format! Try again! \n";
            continue;
        }

        Move move = parse_move(input);

        return move;
    }
}

// validates that move
bool Input::is_valid_format(const string& input){
    if(input.length() != 4 && input.length() != (5)){
        return false;
    }

    // check if within starting square bound
    if (input[0] < 'a' || input[0] > 'h')
        return false;

    if (input[1] < '1' || input[1] > '8')
        return false;

    // check if within ending square bound
    if (input[2] < 'a' || input[2] > 'h')
        return false;

    if (input[3] < '1' || input[3] > '8')
        return false;

    // check if promotion character is good or not
    if (input.length() == 5) {
        char p = input[4];

        if (p != 'q' && p != 'r' && p != 'b' && p != 'n' )
            return false;
    }

    return true;
}

int square_from_input(char file, char rank) {
    return (rank - '1') * 8 + (file - 'a');
}

// parses the move from whatever format into smth validator understands
Move Input::parse_move(const string& input){
    Move move;

    move.from = square_from_input(input[0], input[1]);
    move.to   = square_from_input(input[2], input[3]);

        if (input.length() == 5) {
            switch (input[4]) {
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

    return move;
}