#include "position.h"

void clearPos(Position &pos) {

    for(int i = 0; i<12; i++)

        pos.bitboards[i] = 0ULL;

    pos.white = 0ULL;
    pos.black = 0ULL;
    pos.occupied = 0ULL;
    pos.move_white = true;
    pos.castle_rights = 0;
    pos.en_passant_sq = -1;

};

void updateOcc(Position &pos) {

    pos.white = pos.bitboards[WP] | pos.bitboards[WN] | pos.bitboards[WR] | 
    pos.bitboards[WK] | pos.bitboards[WB] | pos.bitboards[WQ];

    pos.black = pos.bitboards[BP] | pos.bitboards[BN] | pos.bitboards[BR] | 
    pos.bitboards[BB] | pos.bitboards[BK] | pos.bitboards[BQ];

    pos.occupied = pos.white | pos.black;

};


void setStart (Position &pos) {

    clearPos(pos);

    pos.bitboards[WP] = 0x000000000000FF00ULL;
    pos.bitboards[WN] = 0x0000000000000042ULL;
    pos.bitboards[WB] = 0x0000000000000024ULL;
    pos.bitboards[WR] = 0x0000000000000081ULL;
    pos.bitboards[WQ] = 0x0000000000000008ULL;
    pos.bitboards[WK] = 0x0000000000000010ULL;

    pos.bitboards[BP] = 0x00FF000000000000ULL;
    pos.bitboards[BN] = 0x4200000000000000ULL;
    pos.bitboards[BB] = 0x2400000000000000ULL;
    pos.bitboards[BR] = 0x8100000000000000ULL;
    pos.bitboards[BQ] = 0x0800000000000000ULL;
    pos.bitboards[BK] = 0x1000000000000000ULL;

    pos.castle_rights = 0b1111;
    pos.en_passant_sq = -1;
    pos.move_white = true;

    updateOcc(pos);


};