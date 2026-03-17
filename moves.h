#include "position.h"

class Move {

    public:

    int to;
    int from;
    int piece;
    int captured;
    int promotion;

};

struct Undo {
    int old_castle;
    int old_en_passant;
    bool en_passant;
};

void move(Position &pos, const Move& mov, Undo& undo);
void undoMove(Position &pos, const Move& mov, Undo& undo);
void generateMoves(const Position &pos, vector<Move> &moves);
void pawnMoves(const Position &pos, vector<Move> &moves);
int bitScan(U64 x);
void knightMoves(const Position &pos, vector<Move> &moves);
void kingMoves(const Position &pos, vector<Move> &moves);
void bishopMoves(const Position &pos, vector<Move> &moves);
void rookMoves(const Position &pos, vector<Move> &moves);
void queenMoves(const Position &pos, vector<Move> &moves);

