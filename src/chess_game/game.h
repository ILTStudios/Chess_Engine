#pragma once
#include <cstdint>

using namespace std;

#include "input.h"
#include "validator.h"
#include "board.h"

class Game{
    public:
        void init(string FEN);
        void run();
        void load(string moves);

        bool has_ended;
        Validator validator;
        Input input;
        Board board;
    private:

};