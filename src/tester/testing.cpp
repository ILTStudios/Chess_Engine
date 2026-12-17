#include <iostream>
#include <vector>
#include <cstdint>
#include <chrono>
#include <iomanip>

using namespace std;

#include "testing.h"

// Initialises the Tester class
void Tester::init(Board& t_board){
    validator.init();
    board = t_board;
    game.init("std");
}

vector<Move> Tester::generate_moves(){
    vector<Move> moves;

    uint64_t pieces = board.get_occupancy(board.side_to_move);

    while (pieces)
    {
        int from = __builtin_ctzll(pieces);
        pieces &= pieces - 1;

        for (int to = 0; to < 64; ++to)
        {
            Move move;
            move.from = from;
            move.to = to;

            // Try all four promotion pieces when applicable.
            bool promotion = (board.side_to_move == White ? to >= 56 : to < 8) && board.get_piece_type(from) == PieceType::Pawn;

            if (promotion)
            {
                for (PieceType p : {
                    Queen, Rook, Bishop, Knight
                })
                {
                    move.promotion = p;

                    if (validator.is_valid(move, board))
                        moves.push_back(move);
                }
            }
            else
            {
                if (validator.is_valid(move, board))
                    moves.push_back(move);
            }
        }
    }

    return moves;
}

uint64_t Tester::perft(int depth){
    if (depth == 0) return 1;

    uint64_t nodes = 0;

    vector<Move> moves = generate_moves();

    for (Move move : moves)
    {
        Board child = board;

        validator.init_move_type(move, child);
        child.make_move(move);

        nodes += perft(depth - 1);
    }

    return nodes;
}

void Tester::divide(int depth){
    uint64_t total = 0;

    auto moves = generate_moves();

    for (Move move : moves)
    {
        Board child = board;

        validator.init_move_type(move, child);
        child.make_move(move);

        uint64_t nodes = perft(depth - 1);

        cout << move.from << " -> "
                  << move.to << " : "
                  << nodes << '\n';

        total += nodes;
    }

    cout << "Total: " << total << '\n';
}

void Tester::run_perft(){
    int trial;
    cout << "Depth: ";
    cin >> trial;
    cout << "\n";

    for (int depth = 1; depth <= trial; ++depth)
    {
        auto start = chrono::high_resolution_clock::now();

        uint64_t nodes = perft(depth);

        auto end = chrono::high_resolution_clock::now();

        double elapsed_ms =
            chrono::duration<double, milli>(end - start).count();

        double nps = elapsed_ms > 0
            ? nodes / (elapsed_ms / 1000.0)
            : 0;

        cout << "Depth: " << depth
                  << " | Nodes: " << nodes
                  << " | Time: " << fixed << setprecision(3)
                  << elapsed_ms << " ms"
                  << " | Speed: " << setprecision(0)
                  << nps << " nodes/sec\n";

    }
}