#include "ChessBoard.hh"
#include <iostream>

using namespace Student;

int main()
{
    ChessBoard board(8, 8);
    board.createChessPiece(White, Bishop, 2, 0);
    board.createChessPiece(Black, King, 0, 4);
    board.createChessPiece(White, King, 7, 4);

    std::cout << "Initial board:\n";
    std::cout << board.displayBoard().str();

    bool moved = board.movePiece(2, 0, 4, 2);
    std::cout << "Move bishop from (2,0) to (4,2): " << (moved ? "Success" : "Fail") << std::endl;
    std::cout << board.displayBoard().str();

    return 0;
}