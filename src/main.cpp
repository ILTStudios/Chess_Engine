#include <iostream>
#include <cstdint>
#include <vector>
#include <chrono>
#include <iomanip>

using namespace std;

#include "game.h"
#include "types.h"

vector<Move> generate_moves(Board &board, Game &game){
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

                    if (game.validator.is_valid(move, board))
                        moves.push_back(move);
                }
            }
            else
            {
                if (game.validator.is_valid(move, board))
                    moves.push_back(move);
            }
        }
    }

    return moves;
}

uint64_t perft(Board& board, Game& game, int depth){
    if (depth == 0) return 1;

    uint64_t nodes = 0;

    vector<Move> moves = generate_moves(board, game);

    for (Move move : moves)
    {
        Board child = board;

        game.validator.init_move_type(move, child);
        child.make_move(move);

        nodes += perft(child, game, depth - 1);
    }

    return nodes;
}

void divide(Board& board, Game& game, int depth)
{
    uint64_t total = 0;

    auto moves = generate_moves(board, game);

    for (Move move : moves)
    {
        Board child = board;

        game.validator.init_move_type(move, child);
        child.make_move(move);

        uint64_t nodes = perft(child, game, depth - 1);

        cout << move.from << " -> "
                  << move.to << " : "
                  << nodes << '\n';

        total += nodes;
    }

    cout << "Total: " << total << '\n';
}


int main()
{
    Game game;
    game.init("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1");

    Board board = game.board; // Adapt to your actual board member.

    int trial;
    cout << "Depth: ";
    cin >> trial;
    cout << "\n";

    for (int depth = 1; depth <= trial; ++depth)
    {
        auto start = chrono::high_resolution_clock::now();

        uint64_t nodes = perft(board, game, depth);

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

    return 0;
}
