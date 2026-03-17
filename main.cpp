#include <iostream>
#include <vector>
#include "moves.h"
#include "position.h"

void printMoves(const std::vector<Move>& moves) {
    for (const auto& m : moves) {
        cout << "From: " << m.from
                  << " To: " << m.to
                  << " Piece: " << m.piece
                  << endl;
    }

    cout << "Total moves: " << moves.size() << endl;
}

void testMoveGeneration(Position& pos) {

    vector<Move> moves;

    generateMoves(pos, moves);


    printMoves(moves);
}

long long perft(Position &pos, int depth)
{
    if (depth == 0)
        return 1;

    std::vector<Move> moves;
    generateMoves(pos, moves);

    long long nodes = 0;

    for (const Move &m : moves)
    {
        Undo undo;
        move(pos, m, undo);

        nodes += perft(pos, depth - 1);

        undoMove(pos, m, undo);
    }

    return nodes;
}

void perftRoot(Position &pos, int depth)
{
    std::vector<Move> moves;
    generateMoves(pos, moves);

    long long total = 0;

    for (const Move &m : moves)
    {
        Undo undo;
        move(pos, m, undo);

        long long nodes = perft(pos, depth - 1);

        undoMove(pos, m, undo);

        std::cout << m.from << " -> " << m.to << " : " << nodes << std::endl;

        total += nodes;
    }

    std::cout << "Total nodes: " << total << std::endl;
}

void printKnightMoves(const Position& pos)
{
    std::vector<Move> moves;
    generateMoves(pos, moves);

    std::cout << "Knight moves:\n";

    for (const auto& m : moves)
    {
        if (m.piece == WN || m.piece == BN)
        {
            std::cout << "From: " << m.from
                      << " To: " << m.to
                      << " Captured: " << m.captured
                      << std::endl;
        }
    }
}


int main()
{

    Position pos;
    setStart(pos);

    

    std::cout << "Perft depth 1: " << perft(pos, 1) << std::endl;
    std::cout << "Perft depth 2: " << perft(pos, 2) << std::endl;
    std::cout << "Perft depth 3: " << perft(pos, 3) << std::endl;

    return 0;
}