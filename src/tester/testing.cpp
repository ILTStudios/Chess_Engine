
#include <iostream>
#include <vector>
#include <cstdint>
#include <chrono>
#include <iomanip>

using namespace std;

#include "testing.h"

// Initialises the Tester class
void Tester::init(Board& t_board) {
    validator.init();
    board = t_board;
    game.init("std");
}

// Generate all legal moves for a given position
vector<Move> Tester::generate_moves(Board& position) {
    vector<Move> moves;

    uint64_t pieces = position.get_occupancy(position.side_to_move);

    while (pieces) {
        int from = __builtin_ctzll(pieces);
        pieces &= pieces - 1;

        for (int to = 0; to < 64; ++to) {
            Move move{};
            move.from = from;
            move.to = to;

            bool promotion =
                position.get_piece_type(from) == PieceType::Pawn &&
                (position.side_to_move == White ? to >= 56 : to < 8);

            if (promotion) {
                for (PieceType p : {Queen, Rook, Bishop, Knight}) {
                    move.promotion = p;

                    if (validator.is_valid(move, position))
                        moves.push_back(move);
                }
            }
            else {
                if (validator.is_valid(move, position))
                    moves.push_back(move);
            }
        }
    }

    return moves;
}

// Recursive perft
uint64_t Tester::perft(int depth, Board& position) {
    if (depth == 0)
        return 1;

    uint64_t nodes = 0;

    vector<Move> moves = generate_moves(position);

    for (Move move : moves) {
        Board child = position;

        move.type = validator.init_move_type(move, child);
        child.make_move(move);

        nodes += perft(depth - 1, child);
    }

    return nodes;
}

// Divide: show node count for each root move
void Tester::divide(int depth) {
    uint64_t total = 0;

    vector<Move> moves = generate_moves(board);

    for (Move move : moves) {
        Board child = board;

        move.type = validator.init_move_type(move, child);
        child.make_move(move);

        uint64_t nodes = perft(depth - 1, child);

        cout << move.from << " -> "
             << move.to << " : "
             << nodes << '\n';

        total += nodes;
    }

    cout << "Total: " << total << '\n';
}

// Run perft for increasing depths
void Tester::run_perft() {
    int trial;

    cout << "Depth: ";
    cin >> trial;
    cout << "\n";

    for (int depth = 1; depth <= trial; ++depth) {
        auto start = chrono::high_resolution_clock::now();

        uint64_t nodes = perft(depth, board);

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
