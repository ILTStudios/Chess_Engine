# Overview
A chess engine does two things very well. It can validate and navigate the complex world of chess rules, and it can do that very very quickly. 
This repo will give you the ideas and lessons necessary to program your own chess engine! From bitboards, to C++ enum classes, this has a lot to offer.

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

`main.cpp` is the main entry. It can communicate with the tester.h and will eventually move onto helping me play multiple bots against each other

`game.cpp` runs an entire game and makes sure that `board.cpp` `input.cpp` and `validator.cpp` communicate with each other
`input.cpp` parses input and serves it to `validator` who will validate the input and pass it to `board.cpp` that will change the game state.
`moveset.cpp` is a subscript of `validator.cpp` that holds all the movesets
