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
