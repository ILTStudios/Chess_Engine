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
07. [Move Validation](##move-validation)  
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
