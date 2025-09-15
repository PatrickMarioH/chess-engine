#ifndef _CHESSBOARD_H__
#define _CHESSBOARD_H__

#include "ChessPiece.hh"
#include "KingPiece.hh"
#include <list>
#include <vector>
#include <sstream>
#include <iostream>

namespace Student
{

    class ChessBoard
    {
    private:
        int numRows = 0;
        int numCols = 0;
        Color turn = White;
        std::vector<std::vector<ChessPiece *>> board;

    public:
        bool BKR = false;
        bool BKL = false;
        bool WKR = false;
        bool WKL = false;

        Color getTurn() { return turn; }
        ChessBoard(int numRow, int numCol);
        int getNumRows() { return numRows; }
        int getNumCols() { return numCols; }
        ChessPiece *getPiece(int r, int c) { return board.at(r).at(c); }
        std::vector<std::vector<ChessPiece *>> getBoard() { return board; }
        ChessBoard(const ChessBoard &other);
        void createChessPiece(Color col, Type ty, int startRow, int startColumn);
        bool movePiece(int fromRow, int fromColumn, int toRow, int toColumn);
        bool movePieceUnCondit(int fromRow, int fromColumn, int toRow, int toColumn);
        bool isValidMove(int fromRow, int fromColumn, int toRow, int toColumn);
        bool isPieceUnderThreat(int row, int column);
        std::ostringstream displayBoard();
        ~ChessBoard();
    };

}

#endif