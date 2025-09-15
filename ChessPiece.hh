#ifndef _CHESSPIECE_H__
#define _CHESSPIECE_H__

#include "Chess.h"
#include <list>
#include <vector>
#include <sstream>

namespace Student
{

    class ChessBoard;

    class ChessPiece
    {
    public:
        ChessPiece(ChessBoard &board, Color color, int row, int column);
        ChessPiece(const ChessPiece &other) : board(other.board), color(other.color), row(other.row), column(other.column), ty(other.ty) {}
        virtual ~ChessPiece();
        Color getColor();
        Type getType() { return ty; }
        ChessBoard &getBoardRef() { return board; }
        int getRow();
        int getColumn();
        virtual void setPosition(int row, int column);
        virtual bool canMoveToLocation(int toRow, int toColumn);
        virtual const char *toString() = 0;

    private:
        ChessBoard &board;
        Color color;
        int row;
        int column;

    protected:
        Type ty;
    };

}

#endif
