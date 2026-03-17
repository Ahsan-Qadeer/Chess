#include "moves.h"

void move(Position &pos, const Move& mov, Undo& undo) {

    U64 from = 1ULL << mov.from;
    U64 to   = 1ULL << mov.to;

    undo.old_castle = pos.castle_rights;
    undo.old_en_passant = pos.en_passant_sq;
    undo.en_passant = false;
    pos.en_passant_sq = -1;


    //For castling when king moves
    if (mov.piece == WK || mov.piece == BK) {

        if (mov.piece == WK) {

            pos.castle_rights &= 0b1100;

        } else {

            pos.castle_rights &= 0b0011;
        }

    }

    //Rook castling rights change when moved
    if (mov.piece == WR || mov.piece == BR) {

        if (mov.piece == WR){

            if (mov.from == 0)
                pos.castle_rights &= 0b1110;

            else if (mov.from == 7)
                pos.castle_rights &= 0b1101;
        }

        else {

            if (mov.from == 56)
                pos.castle_rights &= 0b1011;

            else if (mov.from == 63)
                pos.castle_rights &= 0b0111;
        }
    }

    //Rook castling rights change when captured
    if (mov.captured == WR || mov.captured == BR) {

        if (mov.captured == WR){

            if (mov.to == 0)
                pos.castle_rights &= 0b1110;

            else if (mov.to == 7)
                pos.castle_rights &= 0b1101;
        }

        else {

            if (mov.to == 56)
                pos.castle_rights &= 0b1011;

            else if (mov.to == 63)
                pos.castle_rights &= 0b0111;
        }
    }

    //For Castling
    if ((mov.piece == WK || mov.piece == BK) && abs(mov.to - mov.from) == 2) {

        if (pos.move_white) {

            if(mov.to == 6){

                pos.bitboards[WR] &= ~(1ULL << 7);
                pos.bitboards[WR] |=  (1ULL << 5);
            }

            else if(mov.to == 2) {

                pos.bitboards[WR] &= ~(1ULL << 0);
                pos.bitboards[WR] |=  (1ULL << 3);

            }            

        }

        else {

            if (mov.to == 62){
                pos.bitboards[BR] &= ~(1ULL << 63);
                pos.bitboards[BR] |=  (1ULL << 61);

            }
            

            else if(mov.to == 58) {
                pos.bitboards[BR] &= ~(1ULL << 56);
                pos.bitboards[BR] |=  (1ULL << 59);

            }

        }
    }

    //For En passant
    if (mov.piece == WP || mov.piece == BP)
    {

        

        if (abs(mov.to - mov.from) == 16)
            pos.en_passant_sq = (mov.to + mov.from) / 2;

        else
            pos.en_passant_sq = -1;
        
        //En passant capture
        if (mov.to == undo.old_en_passant && mov.captured == -1) {
            
            undo.en_passant = true;

            if (pos.move_white)

                pos.bitboards[BP] &= ~(1ULL << (mov.to - 8));

            else

                pos.bitboards[WP] &= ~(1ULL << (mov.to + 8));
        }
    }



    //Removing the piece from the from square
    pos.bitboards[mov.piece] ^= from;

    //Remove the captured piece
    if (mov.captured != -1)

        pos.bitboards[mov.captured] &= ~to;

    
    pos.bitboards[mov.piece] ^= to;

    //For promotion
    if (mov.promotion != -1){

        if (pos.move_white){
            pos.bitboards[WP] ^= to;  
            pos.bitboards[mov.promotion] |= to;
        }

        else{
            pos.bitboards[BP] ^= to;
            pos.bitboards[mov.promotion] |= to;
        }

    }
    
    pos.move_white = !pos.move_white;

    updateOcc(pos);

}


void undoMove(Position &pos, const Move& mov, Undo& undo) {

    U64 from = 1ULL << mov.from;
    U64 to   = 1ULL << mov.to;

    pos.move_white = !pos.move_white;

    //En passant undo
    if (undo.en_passant){

        if (pos.move_white)
            pos.bitboards[BP] |= (1ULL << (mov.to - 8));
        
        else
            pos.bitboards[WP] |= (1ULL << (mov.to + 8));

    }

    pos.bitboards[mov.piece] &= ~to;

    //Promotion undo
    if (mov.promotion != -1)
    {
        pos.bitboards[mov.promotion] &= ~to;
        pos.bitboards[mov.piece] |= to; 
    }


    if (mov.captured != -1)

        pos.bitboards[mov.captured] |= to;

    pos.bitboards[mov.piece] ^= from;



    pos.castle_rights = undo.old_castle;
    pos.en_passant_sq = undo.old_en_passant;

    updateOcc(pos);

}



void generateMoves(const Position &pos, vector<Move> &moves) {

    moves.clear();
    pawnMoves(pos, moves);
    knightMoves(pos, moves);
    kingMoves(pos, moves);
    bishopMoves(pos, moves);
    rookMoves(pos, moves);
    queenMoves(pos, moves);

}

void pawnMoves(const Position &pos, vector<Move> &moves)
{
    U64 empty = ~pos.occupied;

    if (pos.move_white)
    {
        U64 pawns = pos.bitboards[WP];

        U64 single = (pawns << 8) & empty;
        U64 rank8 = 0xFF00000000000000ULL;

        U64 temp = single;
        while (temp)
        {
            int to = bitScan(temp);
            int from = to - 8;

            Move m;
            m.from = from;
            m.to = to;
            m.piece = WP;
            m.captured = -1;

            if ((1ULL << to) & rank8)
            {
                for (int i = WN; i < WK; i++)
                {
                    m.promotion = i;
                    moves.push_back(m);
                }

                temp &= temp - 1;
                continue;
            }

            m.promotion = -1;
            moves.push_back(m);

            temp &= temp - 1;
        }

        U64 rank2 = 0x000000000000FF00ULL;
        U64 doublePush = ((pawns & rank2) << 16) & empty & (empty << 8);

        temp = doublePush;
        while (temp)
        {
            int to = bitScan(temp);
            int from = to - 16;

            Move m;
            m.from = from;
            m.to = to;
            m.piece = WP;
            m.captured = -1;
            m.promotion = -1;

            moves.push_back(m);

            temp &= temp - 1;
        }

        U64 attacksLeft = ((pawns & 0xFEFEFEFEFEFEFEFEULL) << 7) & pos.black;

        temp = attacksLeft;
        while (temp)
        {
            int to = bitScan(temp);
            int from = to - 7;

            int capturedPiece = -1;
            for (int piece = BP; piece <= BK; piece++)
            {
                if (pos.bitboards[piece] & (1ULL << to))
                {
                    capturedPiece = piece;
                    break;
                }
            }

            Move m;
            m.from = from;
            m.to = to;
            m.piece = WP;
            m.captured = capturedPiece;

            if ((1ULL << to) & rank8)
            {
                for (int i = WN; i < WK; i++)
                {
                    m.promotion = i;
                    moves.push_back(m);
                }

                temp &= temp - 1;
                continue;
            }

            m.promotion = -1;
            moves.push_back(m);

            temp &= temp - 1;
        }

        U64 attacksRight = ((pawns & 0x7F7F7F7F7F7F7F7FULL) << 9) & pos.black;

        temp = attacksRight;
        while (temp)
        {
            int to = bitScan(temp);
            int from = to - 9;

            int capturedPiece = -1;
            for (int piece = BP; piece <= BK; piece++)
            {
                if (pos.bitboards[piece] & (1ULL << to))
                {
                    capturedPiece = piece;
                    break;
                }
            }

            Move m;
            m.from = from;
            m.to = to;
            m.piece = WP;
            m.captured = capturedPiece;

            if ((1ULL << to) & rank8)
            {
                for (int i = WN; i < WK; i++)
                {
                    m.promotion = i;
                    moves.push_back(m);
                }

                temp &= temp - 1;
                continue;
            }

            m.promotion = -1;
            moves.push_back(m);

            temp &= temp - 1;
        }

        if (pos.en_passant_sq != -1)
        {
            U64 epSquare = 1ULL << pos.en_passant_sq;

            U64 epLeft = ((pawns & 0xFEFEFEFEFEFEFEFEULL) << 7) & epSquare;
            U64 epRight = ((pawns & 0x7F7F7F7F7F7F7F7FULL) << 9) & epSquare;

            temp = epLeft;
            while (temp)
            {
                int to = bitScan(temp);
                int from = to - 7;

                Move m;
                m.from = from;
                m.to = to;
                m.piece = WP;
                m.captured = -1;
                m.promotion = -1;

                moves.push_back(m);

                temp &= temp - 1;
            }

            temp = epRight;
            while (temp)
            {
                int to = bitScan(temp);
                int from = to - 9;

                Move m;
                m.from = from;
                m.to = to;
                m.piece = WP;
                m.captured = -1;
                m.promotion = -1;

                moves.push_back(m);

                temp &= temp - 1;
            }
        }
    }
    else
    {
        U64 pawns = pos.bitboards[BP];

        U64 single = (pawns >> 8) & empty;
        U64 rank1 = 0x00000000000000FFULL;

        U64 temp = single;
        while (temp)
        {
            int to = bitScan(temp);
            int from = to + 8;

            Move m;
            m.from = from;
            m.to = to;
            m.piece = BP;
            m.captured = -1;

            if ((1ULL << to) & rank1)
            {
                for (int i = BN; i < BK; i++)
                {
                    m.promotion = i;
                    moves.push_back(m);
                }

                temp &= temp - 1;
                continue;
            }

            m.promotion = -1;
            moves.push_back(m);

            temp &= temp - 1;
        }

        U64 rank7 = 0x00FF000000000000ULL;
        U64 doublePush = ((pawns & rank7) >> 16) & empty & (empty >> 8);

        temp = doublePush;
        while (temp)
        {
            int to = bitScan(temp);
            int from = to + 16;

            Move m;
            m.from = from;
            m.to = to;
            m.piece = BP;
            m.captured = -1;
            m.promotion = -1;

            moves.push_back(m);

            temp &= temp - 1;
        }

        U64 attacksLeft = ((pawns & 0xFEFEFEFEFEFEFEFEULL) >> 9) & pos.white;

        temp = attacksLeft;
        while (temp)
        {
            int to = bitScan(temp);
            int from = to + 9;

            int capturedPiece = -1;
            for (int piece = WP; piece <= WK; piece++)
            {
                if (pos.bitboards[piece] & (1ULL << to))
                {
                    capturedPiece = piece;
                    break;
                }
            }

            Move m;
            m.from = from;
            m.to = to;
            m.piece = BP;
            m.captured = capturedPiece;

            if ((1ULL << to) & rank1)
            {
                for (int i = BN; i < BK; i++)
                {
                    m.promotion = i;
                    moves.push_back(m);
                }

                temp &= temp - 1;
                continue;
            }

            m.promotion = -1;
            moves.push_back(m);

            temp &= temp - 1;
        }

        U64 attacksRight = ((pawns & 0x7F7F7F7F7F7F7F7FULL) >> 7) & pos.white;

        temp = attacksRight;
        while (temp)
        {
            int to = bitScan(temp);
            int from = to + 7;

            int capturedPiece = -1;
            for (int piece = WP; piece <= WK; piece++)
            {
                if (pos.bitboards[piece] & (1ULL << to))
                {
                    capturedPiece = piece;
                    break;
                }
            }

            Move m;
            m.from = from;
            m.to = to;
            m.piece = BP;
            m.captured = capturedPiece;

            if ((1ULL << to) & rank1)
            {
                for (int i = BN; i < BK; i++)
                {
                    m.promotion = i;
                    moves.push_back(m);
                }

                temp &= temp - 1;
                continue;
            }

            m.promotion = -1;
            moves.push_back(m);

            temp &= temp - 1;
        }

        if (pos.en_passant_sq != -1)
        {
            U64 epSquare = 1ULL << pos.en_passant_sq;

            U64 epLeft = ((pawns & 0xFEFEFEFEFEFEFEFEULL) >> 9) & epSquare;
            U64 epRight = ((pawns & 0x7F7F7F7F7F7F7F7FULL) >> 7) & epSquare;

            temp = epLeft;
            while (temp)
            {
                int to = bitScan(temp);
                int from = to + 9;

                Move m;
                m.from = from;
                m.to = to;
                m.piece = BP;
                m.captured = -1;
                m.promotion = -1;

                moves.push_back(m);

                temp &= temp - 1;
            }

            temp = epRight;
            while (temp)
            {
                int to = bitScan(temp);
                int from = to + 7;

                Move m;
                m.from = from;
                m.to = to;
                m.piece = BP;
                m.captured = -1;
                m.promotion = -1;

                moves.push_back(m);

                temp &= temp - 1;
            }
        }
    }
}

//Find position of first 1 in the bitboard
int bitScan(U64 x) {

    int index = 0;

    while ((x & 1ULL) == 0) {
        x >>= 1;
        index++;
    }

    return index;
}

void knightMoves(const Position &pos, std::vector<Move> &moves)
{
    const U64 notAFile  = 0xFEFEFEFEFEFEFEFEULL;
    const U64 notABFile = 0xFCFCFCFCFCFCFCFCULL;
    const U64 notHFile  = 0x7F7F7F7F7F7F7F7FULL;
    const U64 notGHFile = 0x3F3F3F3F3F3F3F3FULL;

    if (pos.move_white)
    {
        U64 knights = pos.bitboards[WN];

        while (knights)
        {
            int from = bitScan(knights);
            U64 fromBB = 1ULL << from;

            U64 attacks =
                ((fromBB & notHFile)  << 17) |
                ((fromBB & notAFile)  << 15) |
                ((fromBB & notGHFile) << 10) |
                ((fromBB & notABFile) << 6 ) |
                ((fromBB & notHFile)  >> 15) |
                ((fromBB & notAFile)  >> 17) |
                ((fromBB & notGHFile) >> 6 ) |
                ((fromBB & notABFile) >> 10);

            U64 quiet = attacks & ~pos.occupied;
            U64 captures = attacks & pos.black;

            U64 temp = quiet;
            while (temp)
            {
                int to = bitScan(temp);

                Move m;
                m.from = from;
                m.to = to;
                m.piece = WN;
                m.captured = -1;
                m.promotion = -1;

                moves.push_back(m);

                temp &= temp - 1;
            }

            temp = captures;
            while (temp)
            {
                int to = bitScan(temp);

                int capturedPiece = -1;
                for (int piece = BP; piece <= BK; piece++)
                {
                    if (pos.bitboards[piece] & (1ULL << to))
                    {
                        capturedPiece = piece;
                        break;
                    }
                }

                Move m;
                m.from = from;
                m.to = to;
                m.piece = WN;
                m.captured = capturedPiece;
                m.promotion = -1;

                moves.push_back(m);

                temp &= temp - 1;
            }

            knights &= knights - 1;
        }
    }
    else
    {
        U64 knights = pos.bitboards[BN];

        while (knights)
        {
            int from = bitScan(knights);
            U64 fromBB = 1ULL << from;

            U64 attacks =
                ((fromBB & notHFile) << 17) |
                ((fromBB & notAFile) << 15) |
                ((fromBB & notGHFile) << 10) |
                ((fromBB & notABFile) << 6) |
                ((fromBB & notHFile) >> 15) |
                ((fromBB & notAFile) >> 17) |
                ((fromBB & notGHFile) >> 6) |
                ((fromBB & notABFile) >> 10);
            U64 quiet = attacks & ~pos.occupied;
            U64 captures = attacks & pos.white;

            U64 temp = quiet;
            while (temp)
            {
                int to = bitScan(temp);

                Move m;
                m.from = from;
                m.to = to;
                m.piece = BN;
                m.captured = -1;
                m.promotion = -1;

                moves.push_back(m);

                temp &= temp - 1;
            }

            temp = captures;
            while (temp)
            {
                int to = bitScan(temp);

                int capturedPiece = -1;
                for (int piece = WP; piece <= WK; piece++)
                {
                    if (pos.bitboards[piece] & (1ULL << to))
                    {
                        capturedPiece = piece;
                        break;
                    }
                }

                Move m;
                m.from = from;
                m.to = to;
                m.piece = BN;
                m.captured = capturedPiece;
                m.promotion = -1;

                moves.push_back(m);

                temp &= temp - 1;
            }

            knights &= knights - 1;
        }
    }
}


void kingMoves(const Position &pos, std::vector<Move> &moves)
{
    const U64 notAFile = 0xFEFEFEFEFEFEFEFEULL;
    const U64 notHFile = 0x7F7F7F7F7F7F7F7FULL;

    if (pos.move_white)
    {
        U64 king = pos.bitboards[WK];

        U64 attacks =
            (king << 8) |
            (king >> 8) |
            ((king & notHFile) << 1) |
            ((king & notAFile) >> 1) |
            ((king & notHFile) << 9) |
            ((king & notAFile) << 7) |
            ((king & notHFile) >> 7) |
            ((king & notAFile) >> 9);

        U64 quiet = attacks & ~pos.occupied;
        U64 captures = attacks & pos.black;

        U64 temp = quiet;
        while (temp)
        {
            int to = bitScan(temp);
            int from = bitScan(king);

            Move m;
            m.from = from;
            m.to = to;
            m.piece = WK;
            m.captured = -1;
            m.promotion = -1;

            moves.push_back(m);

            temp &= temp - 1;
        }

        temp = captures;
        while (temp)
        {
            int to = bitScan(temp);
            int from = bitScan(king);

            int capturedPiece = -1;
            for (int piece = BP; piece <= BK; piece++)
            {
                if (pos.bitboards[piece] & (1ULL << to))
                {
                    capturedPiece = piece;
                    break;
                }
            }

            Move m;
            m.from = from;
            m.to = to;
            m.piece = WK;
            m.captured = capturedPiece;
            m.promotion = -1;

            moves.push_back(m);

            temp &= temp - 1;
        }
    }
    else
    {
        U64 king = pos.bitboards[BK];

        U64 attacks =
            (king << 8) |
            (king >> 8) |
            ((king & notHFile) << 1) |
            ((king & notAFile) >> 1) |
            ((king & notHFile) << 9) |
            ((king & notAFile) << 7) |
            ((king & notHFile) >> 7) |
            ((king & notAFile) >> 9);

        U64 quiet = attacks & ~pos.occupied;
        U64 captures = attacks & pos.white;

        U64 temp = quiet;
        while (temp)
        {
            int to = bitScan(temp);
            int from = bitScan(king);

            Move m;
            m.from = from;
            m.to = to;
            m.piece = BK;
            m.captured = -1;
            m.promotion = -1;

            moves.push_back(m);

            temp &= temp - 1;
        }

        temp = captures;
        while (temp)
        {
            int to = bitScan(temp);
            int from = bitScan(king);

            int capturedPiece = -1;
            for (int piece = WP; piece <= WK; piece++)
            {
                if (pos.bitboards[piece] & (1ULL << to))
                {
                    capturedPiece = piece;
                    break;
                }
            }

            Move m;
            m.from = from;
            m.to = to;
            m.piece = BK;
            m.captured = capturedPiece;
            m.promotion = -1;

            moves.push_back(m);

            temp &= temp - 1;
        }
    }
}

void bishopMoves(const Position &pos, std::vector<Move> &moves)
{
    if (pos.move_white)
    {
        U64 bishops = pos.bitboards[WB];

        while (bishops)
        {
            int from = bitScan(bishops);

            int directions[4] = { 9, 7, -7, -9 };

            for (int d = 0; d < 4; d++)
            {
                int sq = from;

                while (true)
                {
                    int file = sq % 8;

                    if (directions[d] == 9  && file == 7) break;
                    if (directions[d] == 7  && file == 0) break;
                    if (directions[d] == -7 && file == 7) break;
                    if (directions[d] == -9 && file == 0) break;

                    sq += directions[d];

                    if (sq < 0 || sq > 63) break;

                    U64 target = 1ULL << sq;

                    if (target & pos.white) break;

                    Move m;
                    m.from = from;
                    m.to = sq;
                    m.piece = WB;
                    m.promotion = -1;

                    if (target & pos.black)
                    {
                        int capturedPiece = -1;
                        for (int piece = BP; piece <= BK; piece++)
                            if (pos.bitboards[piece] & target) { capturedPiece = piece; break; }

                        m.captured = capturedPiece;
                        moves.push_back(m);
                        break;
                    }
                    else
                    {
                        m.captured = -1;
                        moves.push_back(m);
                    }
                }
            }

            bishops &= bishops - 1;
        }
    }
    else
    {
        U64 bishops = pos.bitboards[BB];

        while (bishops)
        {
            int from = bitScan(bishops);

            int directions[4] = { 9, 7, -7, -9 };

            for (int d = 0; d < 4; d++)
            {
                int sq = from;

                while (true)
                {
                    int file = sq % 8;

                    if (directions[d] == 9  && file == 7) break;
                    if (directions[d] == 7  && file == 0) break;
                    if (directions[d] == -7 && file == 7) break;
                    if (directions[d] == -9 && file == 0) break;

                    sq += directions[d];

                    if (sq < 0 || sq > 63) break;

                    U64 target = 1ULL << sq;

                    if (target & pos.black) break;

                    Move m;
                    m.from = from;
                    m.to = sq;
                    m.piece = BB;
                    m.promotion = -1;

                    if (target & pos.white)
                    {
                        int capturedPiece = -1;
                        for (int piece = WP; piece <= WK; piece++)
                            if (pos.bitboards[piece] & target) { capturedPiece = piece; break; }

                        m.captured = capturedPiece;
                        moves.push_back(m);
                        break;
                    }
                    else
                    {
                        m.captured = -1;
                        moves.push_back(m);
                    }
                }
            }

            bishops &= bishops - 1;
        }
    }
}

void rookMoves(const Position &pos, std::vector<Move> &moves)
{
    if (pos.move_white)
    {
        U64 rooks = pos.bitboards[WR];

        while (rooks)
        {
            int from = bitScan(rooks);
            int directions[4] = { 8, -8, 1, -1 };

            for (int d = 0; d < 4; d++)
            {
                int sq = from;

                while (true)
                {
                    int file = sq % 8;

                    if (directions[d] == 1  && file == 7) break;
                    if (directions[d] == -1 && file == 0) break;

                    sq += directions[d];

                    if (sq < 0 || sq > 63) break;

                    U64 target = 1ULL << sq;

                    if (target & pos.white) break;

                    Move m;
                    m.from = from;
                    m.to = sq;
                    m.piece = WR;
                    m.promotion = -1;

                    if (target & pos.black)
                    {
                        int capturedPiece = -1;
                        for (int piece = BP; piece <= BK; piece++)
                            if (pos.bitboards[piece] & target) { capturedPiece = piece; break; }

                        m.captured = capturedPiece;
                        moves.push_back(m);
                        break;
                    }
                    else
                    {
                        m.captured = -1;
                        moves.push_back(m);
                    }
                }
            }

            rooks &= rooks - 1;
        }
    }
    else
    {
        U64 rooks = pos.bitboards[BR];

        while (rooks)
        {
            int from = bitScan(rooks);
            int directions[4] = { 8, -8, 1, -1 };

            for (int d = 0; d < 4; d++)
            {
                int sq = from;

                while (true)
                {
                    int file = sq % 8;

                    if (directions[d] == 1  && file == 7) break;
                    if (directions[d] == -1 && file == 0) break;

                    sq += directions[d];

                    if (sq < 0 || sq > 63) break;

                    U64 target = 1ULL << sq;

                    if (target & pos.black) break;

                    Move m;
                    m.from = from;
                    m.to = sq;
                    m.piece = BR;
                    m.promotion = -1;

                    if (target & pos.white)
                    {
                        int capturedPiece = -1;
                        for (int piece = WP; piece <= WK; piece++)
                            if (pos.bitboards[piece] & target) { capturedPiece = piece; break; }

                        m.captured = capturedPiece;
                        moves.push_back(m);
                        break;
                    }
                    else
                    {
                        m.captured = -1;
                        moves.push_back(m);
                    }
                }
            }

            rooks &= rooks - 1;
        }
    }
}


void queenMoves(const Position &pos, std::vector<Move> &moves)
{
    if (pos.move_white)
    {
        U64 queens = pos.bitboards[WQ];

        while (queens)
        {
            int from = bitScan(queens);
            int directions[8] = { 8, -8, 1, -1, 9, 7, -7, -9 };

            for (int d = 0; d < 8; d++)
            {
                int sq = from;

                while (true)
                {
                    int file = sq % 8;

                    if ((directions[d] == 1  || directions[d] == 9  || directions[d] == -7) && file == 7) break;
                    if ((directions[d] == -1 || directions[d] == 7  || directions[d] == -9) && file == 0) break;

                    sq += directions[d];

                    if (sq < 0 || sq > 63) break;

                    U64 target = 1ULL << sq;

                    if (target & pos.white) break;

                    Move m;
                    m.from = from;
                    m.to = sq;
                    m.piece = WQ;
                    m.promotion = -1;

                    if (target & pos.black)
                    {
                        int capturedPiece = -1;
                        for (int piece = BP; piece <= BK; piece++)
                            if (pos.bitboards[piece] & target) { capturedPiece = piece; break; }

                        m.captured = capturedPiece;
                        moves.push_back(m);
                        break;
                    }
                    else
                    {
                        m.captured = -1;
                        moves.push_back(m);
                    }
                }
            }

            queens &= queens - 1;
        }
    }
    else
    {
        U64 queens = pos.bitboards[BQ];

        while (queens)
        {
            int from = bitScan(queens);
            int directions[8] = { 8, -8, 1, -1, 9, 7, -7, -9 };

            for (int d = 0; d < 8; d++)
            {
                int sq = from;

                while (true)
                {
                    int file = sq % 8;

                    if ((directions[d] == 1  || directions[d] == 9  || directions[d] == -7) && file == 7) break;
                    if ((directions[d] == -1 || directions[d] == 7  || directions[d] == -9) && file == 0) break;

                    sq += directions[d];

                    if (sq < 0 || sq > 63) break;

                    U64 target = 1ULL << sq;

                    if (target & pos.black) break;

                    Move m;
                    m.from = from;
                    m.to = sq;
                    m.piece = BQ;
                    m.promotion = -1;

                    if (target & pos.white)
                    {
                        int capturedPiece = -1;
                        for (int piece = WP; piece <= WK; piece++)
                            if (pos.bitboards[piece] & target) { capturedPiece = piece; break; }

                        m.captured = capturedPiece;
                        moves.push_back(m);
                        break;
                    }
                    else
                    {
                        m.captured = -1;
                        moves.push_back(m);
                    }
                }
            }

            queens &= queens - 1;
        }
    }
}