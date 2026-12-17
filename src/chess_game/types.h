#pragma once
#include <cstdint>

// quick lookups 
static const string PIECE_LETTERS = "pnbrqk";
static const int NUM_PIECE_TYPES = 6;

constexpr uint8_t WHITE_KINGSIDE  = 1 << 0;
constexpr uint8_t WHITE_QUEENSIDE = 1 << 1;
constexpr uint8_t BLACK_KINGSIDE  = 1 << 2;
constexpr uint8_t BLACK_QUEENSIDE = 1 << 3;
//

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
    // this helper just populates it so we can just look it up later on
constexpr Castle_Info CASTELING_INFO[2][2]{
    {
        // White
        // king start, king middle, king end, required empty, required right
        {4, 5, 6, (1ULL << 5) | (1ULL << 6), WHITE_KINGSIDE},
        {4, 3, 2, (1ULL << 1) | (1ULL << 2) | (1ULL << 3), WHITE_QUEENSIDE}
    },
    {
        // Black
        {60, 61, 62, (1ULL << 61) | (1ULL << 62), BLACK_KINGSIDE},
        {60, 59, 58, (1ULL << 57) | (1ULL << 58) | (1ULL << 59), BLACK_QUEENSIDE}
    }
};
//

// an inline function to get opposite color
inline Color opposite(Color color){
    return (color == Color::White) ? Color::Black : Color::White;
}
//