#include <iostream>
#include <cstdint>
#include <vector>
#include <chrono>
#include <iomanip>

using namespace std;

#include "chess_game/game.h"
#include "chess_game/types.h"
#include "tester/testing.h"

int main()
{
    Game game;
    game.init("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1");
    game.run();
    
    return 0;
}
