# Overview
A chess engine does two things very well. It can validate and navigate the complex world of chess rules, and it can do that very very quickly. 
This repo will give you the ideas and lessons necessary to program your own chess engine! From bitboards, to C++ enum classes, this has a lot to offer.

# Contents
1. [Project Layout](#project-layout)
2. [Features]
3. [Representing the Board]
4. [Getting and polishing Input]
5. [Building a robust Board Class]
6. [Initialising Movesets]
7. [Building a robust rudimentary Validator]
8. [Special Moves]
9. [Perft Testing]

## 1. Project Layout
Let's first talk about what this chess engine needs to be able to do. 

1. We get an input from the player (convention is `e2e4` or `e7e8q`) and check a few things:
   - Are both squares valid positions on the board?
   - Are you moving your own piece?
   - Are you trying to move onto one of your own pieces?
2. We then display the board,
3. We check whether that is a psuedo legal move (this is where your movesets come in)
4. We check whether that is a legal move (make sure we don't move into check)
5. If that is all done, we then change our internal representation and change sides

All this can be split into the following roles
1. Main
    - This is where we as many games as we want, and in the future connect other scripts like GUI, MoveGen, and Testing
2. Game
    - This script connects all the internal game functions
3. Board
    - Initiates internal representation of the board
    - Contains helper functions to make moves
    - Contains helper functions to get data like the piece type, color, and occupancy of the current board
5. Input
    - Validates all input and makes sure `Validator` gets the right input it needs
7. Validator
    - Uses `MoveSet` and checks whether a move qualifies as Psuedo Legal + Legal, and passes that information onto `Game`
9. MoveSet
    - Generates all the basic movesets that `Validator` needs.
  
As you can see, it's a lot and most of the difficulty comes from `Validator`. To make things easier with distributing data to each individual script
we also have `Types.h`
```cpp
#pragma once
#include <cstdint>

// quick lookups 
static const string PIECE_LETTERS = "pnbrqk";
static const int NUM_PIECE_TYPES = 6;

constexpr uint8_t WHITE_KINGSIDE  = 1 << 0;
constexpr uint8_t WHITE_QUEENSIDE = 1 << 1;
constexpr uint8_t BLACK_KINGSIDE  = 1 << 2;
constexpr uint8_t BLACK_QUEENSIDE = 1 << 3;
//

// enumerations to make validator easier to read
enum Color : uint8_t {White, Black, NA};
enum PieceType : uint8_t {Pawn, Knight, Bishop, Rook, Queen, King, None};
//

// all the types of moves we can make
enum class MoveType : uint8_t {
    Normal,
    DoublePush,
    Capture,
    EnPassant,
    KingSideCastle,
    QueenSideCastle,
    Promotion,
    PromotionCapture
};
//

// a structure that contains all information about a move
struct Move{
    int from = 0;
    int to = 0;
    MoveType type = MoveType::Normal;
    PieceType promotion  = PieceType::None;
};
//

// a structure for all the goddamn castle right information
struct Castle_Info{
    int king_start;
    int king_middle;
    int king_end;
    uint64_t required_empty;
    uint8_t required_right;
};
    // this helper just populates it so we can just look it up later on
constexpr Castle_Info CASTELING_INFO[2][2]{
    {
        // White
        // king start, king middle, king end, required empty, required right
        {4, 5, 6, (1ULL << 5) | (1ULL << 6), WHITE_KINGSIDE},
        {4, 3, 2, (1ULL << 1) | (1ULL << 2) | (1ULL << 3), WHITE_QUEENSIDE}
    },
    {
        // Black
        {60, 61, 62, (1ULL << 61) | (1ULL << 62), BLACK_KINGSIDE},
        {60, 59, 58, (1ULL << 57) | (1ULL << 58) | (1ULL << 59), BLACK_QUEENSIDE}
    }
};
//

// an inline function to get opposite color
inline Color opposite(Color color){
    return (color == Color::White) ? Color::Black : Color::White;
}
//
```

This script includes...
- Quick lookups for number of pieces and our naming convention
- Castling rights in terms of bits
- Color, PieceType, and MoveType enum classes that are used constantly throughout the scripts
- Move and CastleInfo structs that help when passing data about castling
- A helper function to get the opposite color

A lot of this will make sense later in the other chapters of this repo



## 2. Features
My first attempt was a simple flat array where letters represented the Piece type and Color (capital for White)

I then used `Bitboards` to change the entire structure and make move validation a lot easier

I then moved on with `Enumerations + Structures` to make things a lot easier and faster with lookup tables.

Eventually I will add `Magic Bitboards` to make everything as fast as possible.

## 3. Representing the Board
Let's talk about Board.cpp
```cpp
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
```

This class contains
- A function to initialise the class
- A function to display the board
- Removing and Adding pieces
- Helper Getter functions
- Extra Data like half move clocks
- a 2x6 matrix to track all pieces on board
- a 2x1 matrix to track all occupancy
- A helper for getting bitboards and updating occupancy (which we do sometimes)

The Bitboards work like this.
In a standard start, white pawns line up the entire 2nd rank.
A 64 square board can be represented as a 64 bit number. And for every pawn, we flip one bit to 1
8  0 0 0 0 0 0 0 0
7  0 0 0 0 0 0 0 0
6  0 0 0 0 0 0 0 0
5  0 0 0 0 0 0 0 0
4  0 0 0 0 0 0 0 0
3  0 0 0 0 0 0 0 0
2  1 1 1 1 1 1 1 1
1  0 0 0 0 0 0 0 0
   A B C D E F G H
This is a bitboard to represent all pawn positions. We can do the same for all the 5 other pieces that White owns, and a similar copy for the Black. Hence, the 2x6 matrix

Now that we know this, we can dive into the separate functions that `Board.cpp` has.

### Display
```cpp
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
```
This is really easy. It's a simple terminal GUI. We cycle through all 8 ranks, and cout the current rank.
We then cycle through all 8 files and get the piece type for that square, and use our PieceLetters Lookup table to 
get the character we wish to output. We finally upper case if it's white and then spew it out.

At the end we cout the convention.

### Init
This is a bit more involved. A FEN string, contains all information about a chess position.
rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1

We use the piece letters (upper case for white) to denote what pieces land at which squares, and for empty squares we say the number in one row. We separate ranks by a /
We then write the current turn (w or b) and the Castling rights. Which square can be currently attacked under en passant and the halfmove fullmove numbers respectively.
To initiate the board, we have to extract all that information into our data structures. 

```cpp
    string placement, turn, castle_rights, enpassant, halfmove, fullmove;
    stringstream ss(FEN);
    ss >> placement >> turn >> castle_rights >> enpassant >> halfmove >> fullmove;
```
We start by decomposing FEN into separate variables, each of which we tackle one by one.
```cpp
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
```
We convert the string into integers for half move and full move, and we do the same for en passant.
We can use a switch for castling rights, and simply use an if statement to dictate what side it is to move

```cpp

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
```
We then go through every placement character, if it is `/` we simply move to the next rank
If the character is empty, we move onto the next
We figure out the color and piece type by cycling through the letters
And we adjust the relative bitboard of the piecetype
