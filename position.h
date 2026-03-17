#pragma once
#include <iostream>
#include <cstdint>
#include <vector>

using namespace std;
using U64 = uint64_t;

enum Piece {
    WP, WN, WB, WR, WQ, WK,
    BP, BN, BB, BR, BQ, BK};

class Position { 

    public:

    U64 bitboards[12];
    U64 white;
    U64 black;
    U64 occupied;

    bool move_white;

    int castle_rights;
    int en_passant_sq;

};

void updateOcc(Position &pos);
void clearPos(Position &pos);
void setStart (Position &pos);