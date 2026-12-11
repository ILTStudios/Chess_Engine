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
