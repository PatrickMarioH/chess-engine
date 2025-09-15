#ifndef _ROOKPIECE_H__
#define _ROOKPIECE_H__

#include "ChessPiece.hh"
#include "ChessBoard.hh"
#include <list>
#include <vector>
#include <sstream>

namespace Student
{

    class RookPiece : public ChessPiece
    {
    public:
        RookPiece(ChessBoard &board, Color color, int row, int column);
        bool canMoveToLocation(int toRow, int toColumn);
        const char *toString();
        ~RookPiece() {}
    };

}

#endif
