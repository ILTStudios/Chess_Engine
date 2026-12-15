# Overview
A chess engine does two things very well. It can validate and navigate the complex world of chess rules, and it can do that very very quickly. 
This repo will give you the ideas and lessons necessary to program your own chess engine! From bitboards, to C++ enum classes, this has a lot to offer.

## Table of Contents

00. [Introduction](##introduction)  
01. [Architecture](##architecture)  
02. [Fundamental Concepts](##fundamental-concepts)  
03. [Board Representation](##board-representation)  
04. [Move Representation](##move-representation)  
05. [Move Generation](##move-generation)  
06. [Move Input](##move-input)  
07. [Move Validation](##move-validation)  a# Overview
A chess engine does two things very well. It can validate and navigate the complex world of chess rules, and it can do that very very quickly. 
This repo will give you the ideas and algorithms necessary to program your own chess engine! From bitboards, to C++ enum classes, this has a lot to offer.

## Table of Contents

00. [Introduction](#introduction)  
01. [Architecture](#architecture)  
02. [Fundamental Concepts](#fundamental-concepts)  
03. [Board Representation](#board-representation)  
04. [Move Representation](#move-representation)  
05. [Move Generation](#move-generation)  
06. [Move Input](#move-input)  
07. [Move Validation](#move-validation)  
08. [Game Management](#game-management)  
09. [Testing & Perft](#testing--perft)  
10. [Putting Everything Together](#putting-everything-together)  
11. [Future Development](#future-development)

## Introduction
A Chess Engine is a complex algorithm that allows a computer program to compete in chess. It relies on the computer's speed, and calculation prowess to defeat opponents.

The First Objective of this Project (completed as of 11.12.2026) is to build a program that can successfully validate chess moves and find all legal moves in any given position.

The Second Objective of this Project (not completed yet) is to build a program that can successfully find the best moves in any series of positions, and play them and defeat a human player.

Current Limitations are the Terminal GUI (I have yet to build a proper GUI) and the fact that the second objective is not yet complete.

To compile and execute, run this in the src directory:
```
g++ main.cpp game.cpp board.cpp input.cpp validator.cpp moveset.cpp -o chess
```
and then run chess.exe
```
./chess.exe
```

## Architecture
After having taken a look into the src directory, you should have noticed a lot of individual headers. That's because this project has been broken up into several smaller functions to provide coherence and readability. 

We basically want to do the following functions:
```mermaid
flowchart TD
    A["Player enters move"] --> B["Input parses move"]
    B --> C["Validator classifies move"]
    C --> D["Validator checks legality"]
    D --> E{"Valid move?"}
    E -->|No| A
    E -->|Yes| F["Board makes move"]
    F --> G["Switch side to move"]
    G --> H["Check for game termination"]
    H --> I["Next turn"]
```

To facilitate this, I have the following structure
```mermaid
flowchart TD
A["main.cpp"] --> B["Game.cpp"]
B["Game.cpp"] --> C["Input.cpp"]
B["Game.cpp"] --> D["Board.cpp"]
B["Game.cpp"] --> E["Validator.cpp"]
C["Input.cpp"]
D["Board.cpp"]
E["Validator.cpp"]
F["Moveset.cpp"] --> E["Validator.cpp"]
```

`main.cpp` is the main entry. It can communicate with the tester.h and will eventually move on to running several games at once, providing the entry for the GUI, and all other supplementary programs this project needs.

`game.cpp` runs an entire game and makes sure that `board.cpp` `input.cpp` and `validator.cpp` communicate with each other

`input.cpp` parses input and serves it to `validator.cpp` who will validate the input and pass it to `board.cpp` that will change the game state.

`moveset.cpp` is a subscript of `validator.cpp` that holds all the movesets

There is an extra `types.h` that serves all scripts, and contains fundamental information and lookup tables, and works as the common language between all the scripts. Ensuring that each script gets information they can understand.

## Fundamental Concepts
To understand everything after this, we have to talk about a few things.

### Coordinate Systems and Indexing
A chess board follows the following index.

<img width="350" height=auto alt="image" src="https://github.com/user-attachments/assets/a8e5ea02-1900-48dd-9980-ce9f7ee7aa5a" />
<br><br>
Rank 1 is the White Backline, and Rank 8 is the Black backline.
Going from a1 to h1, we count 0 - 7, and then from a2 to h2 8 - 13, and so on until h8 or 63.
That is the convention that chess follows, and that this program follows

### Bitboards
To represent the board, we are using a simple 64 bit integer. Which we can convert into a 8x8 grid.
We then represent each piece with a bitboard.
For example all starting White Pawns and Black Pawns are
```
0 0 0 0 0 0 0 0              0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0              1 1 1 1 1 1 1 1 
0 0 0 0 0 0 0 0              0 0 0 0 0 0 0 0 
0 0 0 0 0 0 0 0              0 0 0 0 0 0 0 0 
0 0 0 0 0 0 0 0              0 0 0 0 0 0 0 0 
0 0 0 0 0 0 0 0              0 0 0 0 0 0 0 0 
1 1 1 1 1 1 1 1              0 0 0 0 0 0 0 0 
0 0 0 0 0 0 0 0              0 0 0 0 0 0 0 0 
  
  White Pawns                  Black Pawns
```
Each full bit (1) represents where a piece is, and we have 12 bitboards like these to represent all 12 pieces. Black and white for each Rook, Bishop, Knight, King, Queen, and Pawn.

### Bitwise Operations
Suppose we have two 4 bit integers, 0101 and 1010. On these bits we can perform two actions and two comparisons. 
```
|=: It basically combines both integers together, flipping every bit from each
For Example,
    0101 |= 1010 --> 1111 (Logical OR)
    0100 |= 0010 --> 0110 (Logical OR)

&=: It combines both but only flips every common bit
For Example,
    0101 &= 1100 --> 0100 (Logical AND)
    1101 &= 1001 --> 1001 (Logical AND)
```

The same can be used for comparisons.

### Enumerations and Structures
To pass moves around, we can do two things. 
Every function has int move_from and int move_to, or it contains a structure called Move that contains all information.
We can call information from Move using
```cpp
int from = move.from;
int to = move.to;
```
The structure itself looks like this: 

```cpp
struct Move{
    int from = 0;
    int to = 0;
    MoveType type = MoveType::Normal;
    PieceType promotion  = PieceType::None;
};
```

An Enumeration turns a set ordered list, into indexes we can use across the program.
For example, instead of keeping move order with a single bit integer where 0 is black and 1 is white. We can enumerate that for the entire program.
```cpp
enum Color : uint8_t {White, Black, NA};
```
So instead of saying,
```cpp
void Move(int side_to_move, int from, int to){
  if(side_to_move == 0){
    move_piece(from, to)
  }
}
```

We can say,
```cpp
void Move(Color color, Move move){
  if(color == Color::White){
    move_piece(move.from, move.to)
  }
}
```

These structures and enumerations lead to cleaner code and also contain a lot more information.

### Move Representation and FEN
A move is represented two ways. Chess coordinate, or square index.
For example, Moving the pawn e2 to the space e4 is either `e2e4` or square index 12 to 28.

FEN is a string that represents an entire chess game state.
```
r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1
```
Every piece type is written as a letter
```
Rook - R, r
Bishop - B, b
Knight - N, n
King - K, k
Queen - Q, q
Pawn - P, p
```
Where an upper case denotes a white piece. 

Every integer is a row of empty spaces, where files are split with the character `/`
```
The first section is the placement, 
Second section tells us whose turn it is
Third section tells us which castling rights we have, for both colors and both sides 
We then have the square where en passant is possible
and then we have the half and full move clocks respectively.
```
And that is everything as a prerequisite you need to know!

## Board Representation
```cpp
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
```

The Board.h speaks for itself. 
A few thing to note is that we have several getter functions. This is to prevent sensitive information about game state being publicly available to all scripts.

### Main Data
The main representation is 
```cpp
        uint64_t pieces[2][6] = {};
        uint64_t occupancy[2] = {};

        uint64_t& bitboard(Color color, PieceType type);
```
`pieces` is a 64 bit integer containing all 6 pieces from White and Black in a neat 2x6 matrix
`occupancy` is just a list of 2 64 bit integers that contain a bitboard to represent every square that has a piece. 
We then have the following function,
```cpp
uint64_t& Board::bitboard(Color color, PieceType type) {
    return pieces[color][type];
}
```
This way we can easily call ```board.get_bitboard(White, Pawn);``` to get the white pawn bitboard.

### Getter Helpers
Let's now talk about all 4 helper functions.
```cpp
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
```

The layer two are just simple return functions.

```get_piece_color()``` needs a square index input that it then converts into a bitboard to act as a mask. We then pass this mask over both occupancy colors and if there is a full bit in one of both, we return the color.

```get_piece_type()``` does the same but it loops over all piece types `pbnqkr` until it finds a full bit.
(read types.h if you wish to understand lookups like `NUM_PIECE_TYPES`)

### Initialising a Board
Now lets read ```void Board::init(string FEN){}```
The first two steps are to clear all memory, and set a std FEN if prompted.
```cpp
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
```

We then decompose the FEN string into its separate components.

```cpp
    // decompose the FEN string
    string placement, turn, castle_rights, enpassant, halfmove, fullmove;
    stringstream ss(FEN);
    ss >> placement >> turn >> castle_rights >> enpassant >> halfmove >> fullmove;
    //
```

We can then Deal with the easy things like move clocks, enpassant, castle rights, and turn.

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

This is the larger chunk of the program. Handling placement.
We loop over every character in placement.
If it is a `/` we increase the rank and reset the file
If it is a digit, we increment the file and continue onwards.
If it is a piece, we set its color and type and then use the `|=` operand to set the bitboard for that piece type

```cpp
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
```

We can then update the occupancy bitboards separately.

There are more functions in this script, but we will talk about them later.

## Move Representation
```cpp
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
```

`types.h` contains information for our enumerations for Colors and Piecetypes, as well as our structures for Moves and Castling.

First we have to talk about the 8 types of moves in Chess. Each have their own rules and must be set and given to validator before it can dictate if that move is valid.

The structure `Move` contains data about our move. Specifically from where to where we are moving, the type of promotion (if any) and the type of move which is set to Normal as a default.

Castling, as we will see later, is a pain in the ass. So I wrote up a structure for that too that contains all the necessary castle information we need.

## Move Generation
This is our first bit of chess programming.

When we get a request for a move from `input.cpp`, we need to figure out if that move is valid or not. The first part of that is figuring out whether that piece is allowed to move like that. 
Pawns only move up 1, however they can double push on their first go, en passant, and promote.
Knights move in an L, etc etc
Each piece has its own set of moves for each square.

We can generate a 64 long list of 64 bit integers, that represents which bits a piece can move to for every square.

```cpp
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
```

That is the job of `moveset.cpp`

Notice that pawns have a move and capture list, since they occur during fundamentally different situations. Situations that `validator.cpp` will figure out and deal with which one to use, and when

Lets go over something like `uint64_t bishop_moves[64] = {}` first.

```cpp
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
```
For every square, a bishop can move diagonally. We can represent this as a shift of rank and file. 
Moving NE is +1 in rank and +1 in file, Moving NW is +1 in rank and -1 in file, etc etc

We loop over the entire game board, and we find the square index for rank and file separately.
We make a new empty mask (which we will populate with all moves possible from that square)
Then we essentially keep iterating over the rank and file shifts and append the resulting mask to the bishop_moves list.
Note that the while loop prevents us going off the board. 
We can do this for all pieces granted that we know their rank and file shift conventions.

However, Pawns are a bit more involved. 

```cpp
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
```

We basically loop over all 64 squares, if they are at the starting file we allow for double pushes, if not we adjust for normal and captures. Captures are basically just pushing, but one to the side.

## Move Input and Parsing
The main crux of `input.h` is 
```cpp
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
```
It ensures that our Inputs are from the board, and to the board (prevents any z16y36) bullshit, and thats it.
The entire input class can be summed into just that. The program itself is quite trivial to understand.

## Move Validation
```cpp
class Validator{
    public:
        MoveType init_move_type(Move move, Board& board); 
        bool is_valid(Move& move, Board& board);
        bool is_in_check(Board& board, Color color);
        bool has_legal_moves(Color color, Board& board);
        void init();
    private:
        MoveSet moveset;
        bool is_square_attacked(Board& board, Color color, int target);
};
```
My validator class itself isn't too expansive. The function `game.cpp` uses is `bool is_valid(Move& move, Board&board);`. All other functions stem off from this one. The other public functions are because scripts like `game.cpp` (for checkmate / stalemate validation) or `types.cpp` (for finding legal moves) need them.

`MoveType init_move_type(Move move, Board& board)`: Initialises the `MoveSet` class and loads the movesets into validator.
The other functions are self explanatory in their function.

### Structure of is_valid()
```mermaid
flowchart TD
A["Is that your piece?"] --> B["Is your piece there?"]
B["Is your piece there?"] --> C["Is that a psuedo legal move?"]
C["Is that a psuedo legal move?"] --> D["Is that a legal move?"]
D["Is that a legal move?"] --> E["Legal Move!"]
E["Legal Move!"]
```

The first couple checks are quite easy and straight forward. We need to validate that you are 
1. Moving your own piece
2. Moving a piece that is on the board

```cpp
    // Is that your piece?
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
```

A Psuedo Legal move is a move that is possible and depends on move types and move sets
A Legal move is checked by making that Psuedo Legal move and checking whether that leaves you in check or not.

### Psuedo Legal Moves
This is handled by a switch dependent on the piece type
```cpp
switch(board.get_piece_type(move.from)):
...
```

Piece types like Knights, Bishops, Rooks, and Queens are relatively easy.
Aside from Knights, all we need to do is check whether that move is within our movesets, and whether the path to that square index is clear or not.

```cpp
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
```

This is where a supplementary function `is_path_clear(move, board)` comes in handy.

It calculates the ranks and files we are moving from and to, and then finds the rank and file difference. It then produces a step or shift. Basically instead of hard coding rank and file offsets, we calculate the direction in which we want to travel. (N NE E SE S SW W NW)

We then find the concatenated total occupation bitboard (to check whether we are colliding with any piece while travelling) and move the piece one square by one towards `move.to`. If at any point we collide with a piece, we return false. and the path is declared not clear.
```cpp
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
```

The Pawn and King movesets are more difficult due to the special moves En Passant, Promotion, Double Push, and Castling.
```cpp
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
```

For Pawns we ask the following questions.
- Are we capturing a piece or not?
- If we aren't, are we doing a double push or not?
- If we aren't, and doing a double push, is the path clear?
- If we are, make sure we do not capture empty squares or ally pieces
- If we are, and it is empty, make sure we are moving into an en passant square

As long as all these questions are answered, we will be fine. Here you can see how enumerations + careful structuring of the `board.h` class helps a lot.

```cpp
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
```

Similarly for the King, we ask the following questions
- Are we castling?
- If so,
      - Do we have the rights?
      - Are the squares in between empty?
      - Is the king in check?
      - Is the king passing through attacked squares?
      - Is the destination attacked?
- If not, is that within our moveset.

This piece requires a couple more functions.
- `is_in_check()`
- `is_square_attacked()`

08. [Game Management](##game-management)  
09. [Testing & Perft](##testing--perft)  
10. [Putting Everything Together](##putting-everything-together)  
11. [Future Development](##future-development)

## 00. Introduction
A Chess Engine is a complex algorithm that allows a computer program to compete in chess. It relies on the computer's speed, and calculation prowess to defeat opponents.

The First Objective of this Project (completed as of 11.12.2026) is to build a program that can successfully validate chess moves and find all legal moves in any given position.

The Second Objective of this Project (not completed yet) is to build a program that can successfully find the best moves in any series of positions, and play them and defeat a human player.

Current Limitations are the Terminal GUI, I have yet to build a proper GUI, and the fact that the second objective is not yet complete.

To compile and execute, run this in the src directory:
```
g++ main.cpp game.cpp board.cpp input.cpp validator.cpp moveset.cpp -o chess
```
and then run chess.exe

## 01. Architecture
After having taken a look into the src directory, you should have noticed a lot of individual headers. That's because this project has been broken up into several smaller functions to provide coherence and readability. 

We basically want to do the following functions:
```mermaid
flowchart TD
    A["Player enters move"] --> B["Input parses move"]
    B --> C["Validator classifies move"]
    C --> D["Validator checks legality"]
    D --> E{"Valid move?"}
    E -->|No| A
    E -->|Yes| F["Board makes move"]
    F --> G["Switch side to move"]
    G --> H["Check for game termination"]
    H --> I["Next turn"]
```

To facilitate this, I have the following structure
```mermaid
flowchart TD
A["main.cpp"] --> B["Game.cpp"]
B["Game.cpp"] --> C["Input.cpp"]
B["Game.cpp"] --> D["Board.cpp"]
B["Game.cpp"] --> E["Validator.cpp"]
C["Input.cpp"]
D["Board.cpp"]
E["Validator.cpp"]
F["Moveset.cpp"] --> E["Validator.cpp"]
```

`main.cpp` is the main entry. It can communicate with the tester.h and will eventually move onto helping me play multiple bots against each other.

`game.cpp` runs an entire game and makes sure that `board.cpp` `input.cpp` and `validator.cpp` communicate with each other

`input.cpp` parses input and serves it to `validator` who will validate the input and pass it to `board.cpp` that will change the game state.

`moveset.cpp` is a subscript of `validator.cpp` that holds all the movesets

There is an extra `types.h` that serves all scripts, and contains fundamental information and lookup tables, and works as the common language between all the scripts. Ensuring that each script gets information they can understand.

## 02. Fundamental Concepts
To understand everything after this, we have to talk about a few things.

### Coordinate Systems and Indexing
A chess board follows the following index.
<img width="522" height="517" alt="image" src="https://github.com/user-attachments/assets/a8e5ea02-1900-48dd-9980-ce9f7ee7aa5a" />
Rank 1 is the White Backline, and Rank 8 is the Black backline.
Going from a1 to h1, we count 0 - 7, and then from a2 to h2 8 - 13, and so on until h8 or 63.
That is the convention that chess follows, and that this program follows

### Bitboards
To represent the board, we are using a simple 64 long integer. Which we can convert into a 8x8 grid.
We then represent each piece with a bitboard.
For example all starting White Pawns and Black Pawns are
```
0 0 0 0 0 0 0 0              0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0              1 1 1 1 1 1 1 1 
0 0 0 0 0 0 0 0              0 0 0 0 0 0 0 0 
0 0 0 0 0 0 0 0              0 0 0 0 0 0 0 0 
0 0 0 0 0 0 0 0              0 0 0 0 0 0 0 0 
0 0 0 0 0 0 0 0              0 0 0 0 0 0 0 0 
1 1 1 1 1 1 1 1              0 0 0 0 0 0 0 0 
0 0 0 0 0 0 0 0              0 0 0 0 0 0 0 0 
```
Each full bit (1) represents where a piece is, and we have 12 bitboards like these to represent all 12 pieces. Black and white for each Rook, Bishop, Knight, King, Queen, and Pawn.

### Bitwise Operations
Suppose we have two 4 bit integers, 0101 and 1010. On these bits we can perform two actions and two comparisons. 
|=: 0101 |= 1010 --> 1111 and 0100 |= 0010 --> 0110 (Logical OR)
&=: 0101 &= 1100 --> 0100 and 1101 &= 1001 --> 1001 (Logical AND)
The same can be used for comparisons.

### Enumerations and Structures
To pass moves around, we can do two things. 
Every function has int move_from and int move_to, or it contains a structure called Move that contains all information.
We can call information from Move using
```cpp
int from = move.from;
int to = move.to;
```
The structure itself looks like this: 

```cpp
struct Move{
    int from = 0;
    int to = 0;
    MoveType type = MoveType::Normal;
    PieceType promotion  = PieceType::None;
};
```

An Enumeration turns a set ordered list, into indexes we can use across the program.
For example, instead of keeping move order with a single bit integer where 0 is black and 1 is white. We can enumerate that for the entire program.
```cpp
enum Color : uint8_t {White, Black, NA};
```
So instead of saying if(side_to_move == 0) we can say if(side_to_move == Color::White).

### Move Representation and FEN
A move is represented two ways. Chess coordinate, or square index.
For example, Moving the pawn e2 to the space e4 is either `e2e4` or square index 12 to 28.

FEN is a string that represents an entire chess game state.
```
r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1
```
Every piece type is written as a letter
Rook - R, r
Bishop - B, b
Knight - N, n
King - K, k
Queen - Q, q
Pawn - P, p
Where an upper case denotes a white piece. 

Every integer is a row of empty spaces, where files are split with the character `/`

The first section is the placement, 
Second section tells us whose turn it is
Third section tells us which castling rights we have, for both colors and both sides 
We then have the square where en passant is possible
and then we have the half and full move clocks respectively.

And that is everything as a prerequisite you need to know!

## 03. Board Representation
```cpp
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
```

The Board.h speaks for itself. 
A few thing to note is that we have several getter functions. This is to prevent sensitive information about game state being publicly available to all scripts.

### Main Data
The main representation is 
```cpp
        uint64_t pieces[2][6] = {};
        uint64_t occupancy[2] = {};

        uint64_t& bitboard(Color color, PieceType type);
```
Pieces is a 64 bit integer containing all 6 pieces from White and Black in a neat 2x6 matrix
Occupancy is just a list of 2 64 bit integers that contain a bitboard to represent every square that has a piece. 
We then have the following function,
```cpp
uint64_t& Board::bitboard(Color color, PieceType type) {
    return pieces[color][type];
}
```
This way we can easily call ```board.get_bitboard(White, Pawn);``` to get the white pawn bitboard.

### Getter Helpers
Let's now talk about all 4 helper functions.
```cpp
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
```

The layer two are just simple return functions.

```get_piece_color()``` needs a square index input that it then converts into a bitboard to act as a mask. We then pass this mask over both occupancy colors and if there is a full bit in one of both, we return the color.

```get_piece_type()``` does the same but it loops over all piece types `pbnqkr` until it finds a full bit.
(read types.h if you wish to understand lookups like `NUM_PIECE_TYPES`)

### Initialising a Board
Now lets read ```void Board::init(string FEN){}```
The first two steps are to clear all memory, and set a std FEN if prompted.
```cpp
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
```

We then decompose the FEN string into its separate components.

```cpp
    // decompose the FEN string
    string placement, turn, castle_rights, enpassant, halfmove, fullmove;
    stringstream ss(FEN);
    ss >> placement >> turn >> castle_rights >> enpassant >> halfmove >> fullmove;
    //
```

We can then Deal with the easy things like move clocks, enpassant, castle rights, and turn.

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

This is the larger chunk of the program. Handling placement.
We loop over every character in placement.
If it is a `/` we increase the rank and reset the file
If it is a digit, we increment the file and continue onwards.
If it is a piece, we set its color and type and then use the `|=` operand to set the bitboard for that piece type

```cpp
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
```

We can then update the occupancy bitboards separately.

There are more functions in this script, but we will talk about them later.

## 04. Move Representation
```cpp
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
```

`types.h` contains information for our enumerations for Colors and Piecetypes, as well as our structures for Moves and Castling.

First we have to talk about the 8 types of moves in Chess. Each have their own rules and must be set and given to validator before it can dictate if that move is valid.

The structure `Move` contains data about our move. Specifically from where to where we are moving, the type of promotion (if any) and the type of move which is set to Normal as a default.

Castling, as we will see later, is a pain in the ass. So I wrote up a structure for that too that contains all the necessary castle information we need.

## 05. Move Generation
This is our first bit of chess programming.

When we get a request for a move from `input.cpp`, we need to figure out if that move is valid or not. The first part of that is figuring out whether that piece is allowed to move like that. 
Pawns only move up 1, however they can double push on their first go, en passant, and promote.
Knights move in an L, etc etc
Each piece has its own set of moves for each square.

We can generate a 64 long list of 64 bit integers, that represents which bits a piece can move to for every square.

```cpp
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
```

That is the job of `moveset.cpp`

Notice that pawns have a move and capture list, since they occur during fundamentally different situations. Situations that `validator.cpp` will figure out and deal with.

Lets go over something like `uint64_t bishop_moves[64] = {}` first.

```cpp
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
```
For every square, a bishop can move diagonally. We can represent this as a shift of rank and file. 
Moving NE is +1 in rank and +1 in file, Moving NW is +1 in rank and -1 in file, etc etc

We loop over the entire game board, and we find the square index for rank and file separately.
We make a new empty mask (which we will populate with all moves possible from that square)
Then we essentially keep iterating over the rank and file shifts and append the resulting mask to the bishop_moves list.
Note that the while loop prevents us going off the board. 
We can do this for all pieces granted that we know their rank and file shift conventions.

However, Pawns are a bit more involved. 

```cpp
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
```

We basically loop over all 64 squares, if they are at the starting file we allow for double pushes, if not we adjust for normal and captures. Captures are basically just pushing, but one to the side.

## 06. Move Input and Parsing
The main crux of `input.h` is 
```cpp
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
```
It ensures that our Inputs are from the board, and to the board (prevents any z16y36) bullshit, and thats it.
The entire input class can be summed into just that. The program itself is quite trivial to understand.

## 07. Move Validation
```cpp
class Validator{
    public:
        MoveType init_move_type(Move move, Board& board); 
        bool is_valid(Move& move, Board& board);
        bool is_in_check(Board& board, Color color);
        bool has_legal_moves(Color color, Board& board);
        void init();
    private:
        MoveSet moveset;
        bool is_square_attacked(Board& board, Color color, int target);
};
```
My validator class itself isn't too expansive. The function `game.cpp` uses is `bool is_valid(Move& move, Board&board);`. All other functions stem off from this one. The other public functions are because scripts like `game.cpp` (for checkmate / stalemate validation) or `types.cpp` (for finding legal moves) need them.

`MoveType init_move_type(Move move, Board& board)`: Initialises the `MoveSet` class and loads the movesets into validator.
The other functions are self explanatory in their function.

### Structure of is_valid()
```mermaid
flowchart TD
A["Is that your piece?"] --> B["Is your piece there?"]
B["Is your piece there?"] --> C["Is that a psuedo legal move?"]
C["Is that a psuedo legal move?"] --> D["Is that a legal move?"]
D["Is that a legal move?"] --> E["Legal Move!"]
E["Legal Move!"]
```

The first couple checks are quite easy and straight forward. We need to validate that you are 
1. Moving your own piece
2. Moving a piece that is on the board

```cpp
    // Is that your piece?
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
```

A Psuedo Legal move is a move that is possible and depends on move types and move sets
A Legal move is checked by making that Psuedo Legal move and checking whether that leaves you in check or not.

### Psuedo Legal Moves
This is handled by a switch dependent on the piece type
```cpp
switch(board.get_piece_type(move.from)):
...
```

Piece types like Knights, Bishops, Rooks, and Queens are relatively easy.
Aside from Knights, all we need to do is check whether that move is within our movesets, and whether the path to that square index is clear or not.

```cpp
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
```

This is where a supplementary function `is_path_clear(move, board)` comes in handy.

It calculates the ranks and files we are moving from and to, and then finds the rank and file difference. It then produces a step or shift. Basically instead of hard coding rank and file offsets, we calculate the direction in which we want to travel. (N NE E SE S SW W NW)

We then find the concatenated total occupation bitboard (to check whether we are colliding with any piece while travelling) and move the piece one square by one towards `move.to`. If at any point we collide with a piece, we return false. and the path is declared not clear.
```cpp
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
```

The Pawn and King movesets are more difficult due to the special moves En Passant, Promotion, Double Push, and Castling.
```cpp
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
```

For Pawns we ask the following questions.
- Are we capturing a piece or not?
- If we aren't, are we doing a double push or not?
- If we aren't, and doing a double push, is the path clear?
- If we are, make sure we do not capture empty squares or ally pieces
- If we are, and it is empty, make sure we are moving into an en passant square

As long as all these questions are answered, we will be fine. Here you can see how enumerations + careful structuring of the `board.h` class helps a lot.

```cpp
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
```

Similarly for the King, we ask the following questions
- Are we castling?
- If so,
      - Do we have the rights?
      - Are the squares in between empty?
      - Is the king in check?
      - Is the king passing through attacked squares?
      - Is the destination attacked?
- If not, is that within our moveset.

This piece requires a couple more functions.
- `is_in_check()`
- `is_square_attacked()`
