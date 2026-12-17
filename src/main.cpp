#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

#include "chess_game/game.h"
#include "chess_game/types.h"
#include "tester/testing.h"

// int main()
// {
//     Game game;
//     game.init("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1");
//     game.run();
    
//     return 0;
// }

enum class Mode
{
    PLAY,
    LOAD,
    FEN,
    PERFT,
    HELP
};

struct Config
{
    Mode mode = Mode::PLAY;

    string filename;
    string fen;
};


// parsing the arguement
void print_help()
{
    cout << "\nChess Engine\n"
         << "Usage:\n\n"
         << "  chess.exe play\n"
         << "  chess.exe load <filename>\n"
         << "  chess.exe fen \"<FEN>\"\n"
         << "  chess.exe perft [depth]\n"
         << "  chess.exe --help\n\n";
}

Config parse_arguments(int argc, char* argv[])
{
    Config config;

    if (argc < 2)
        return config;

    string mode = argv[1];

    if (mode == "--help" || mode == "-h")
    {
        config.mode = Mode::HELP;
    }
    else if (mode == "play")
    {
        config.mode = Mode::PLAY;
    }
    else if (mode == "load")
    {
        if (argc < 3)
            throw invalid_argument("Missing filename.");

        config.mode = Mode::LOAD;
        config.filename = argv[2];
    }
    else if (mode == "fen")
    {
        if (argc < 3)
            throw invalid_argument("Missing FEN string.");

        config.mode = Mode::FEN;
        config.fen = argv[2];
    }
    else if (mode == "perft")
    {
        config.mode = Mode::PERFT;

        if (argc >= 3)
        {
            config.fen = argv[2];
        }
    }
    else
    {
        throw invalid_argument("Unknown mode: " + mode);
    }

    return config;
}
//

// arguement executions
void run_game()
{
    Game game;

    game.init("std");
    game.run();
}

void load_game(const string& filename)
{
    Game game;

    // Implement this using your Game loading interface.
    // Example:
    // game.load(filename);
    cout << "not finished developing" << endl;
    game.run();
}

void start_from_fen(const string& fen)
{
    Game game;

    game.init(fen);
    game.run();
}

void run_perft(string FEN)
{
    Game game;
    if(FEN == "kiwipete"){
        FEN = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";
    }
    if(FEN == "std"){
        FEN = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    }
    game.init(FEN);

    Tester test;

    // Adapt these calls to your Tester interface.
    test.init(game.board);
    test.run_perft();
}
//

// entry
int main(int argc, char* argv[])
{
    cout << "\nChess Engine\n"
        << "Usage:\n\n"
        << "  chess.exe play\n"
        << "  chess.exe load <filename>\n"
        << "  chess.exe fen \"<FEN>\"\n"
        << "  chess.exe perft [depth]\n"
        << "  chess.exe --help\n"
        << "-----------------------------\n";
    try
    {
        Config config = parse_arguments(argc, argv);

        switch (config.mode)
        {
            case Mode::PLAY:
                run_game();
                break;

            case Mode::LOAD:
                load_game(config.filename);
                break;

            case Mode::FEN:
                start_from_fen(config.fen);
                break;

            case Mode::PERFT:
                run_perft(config.fen);
                break;

            case Mode::HELP:
                print_help();
                break;
        }
    }
    catch (const exception& e)
    {
        cerr << "\nError: " << e.what() << '\n';
        print_help();
        return 1;
    }

    return 0;
}
//