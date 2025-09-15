#include "PawnPiece.hh"
#include "ChessPiece.hh"
#include "ChessBoard.hh"
#include <iostream>

using Student::ChessBoard;
using Student::ChessPiece;
using Student::PawnPiece;

PawnPiece::PawnPiece(ChessBoard &board, Color color, int row, int column)
    : ChessPiece(board, color, row, column)
{
    ty = Pawn;
}

bool PawnPiece::canMoveToLocation(int toRow, int toColumn)
{
    int currRow = getRow();
    int currCol = getColumn();
    Color color = getColor();
    int numBlock = toRow - currRow;

    if ((toRow == currRow) && (toColumn == currCol))
    {
        return false;
    }

    int direction;
    if (color == White)
    {
        direction = 1;
    }
    else
    {
        direction = -1;
    }

    bool preCheck = false;

    if (toColumn == currCol)
    {
        if ((numBlock == direction) && (getBoardRef().getPiece(toRow, toColumn) == nullptr))
        {
            preCheck = true;
        }
        else if ((numBlock == 2 * direction) && (currRow == (color == White ? 1 : 6)) && (getBoardRef().getPiece(currRow + direction, currCol) == nullptr) && (getBoardRef().getPiece(toRow, toColumn) == nullptr))
        {
            preCheck = true;
        }
    }

    if ((numBlock == direction) && (abs(toColumn - currCol) == 1))
    {
        if (getBoardRef().getPiece(toRow, toColumn) != nullptr && getBoardRef().getPiece(toRow, toColumn)->getColor() != color)
        {
            preCheck = true;
        }
    }

    ChessBoard boardObj(getBoardRef());

    if (preCheck)
    {
        boardObj.movePieceUnCondit(currRow, currCol, toRow, toColumn);
    }

    for (int r = 0; r < boardObj.getNumRows(); r++)
    {
        for (int c = 0; c < boardObj.getNumCols(); c++)
        {
            if (boardObj.getPiece(r, c) != nullptr)
            {
                if ((boardObj.getPiece(r, c)->getType() == King) && (boardObj.getPiece(r, c)->getColor() == getColor()))
                {
                    if (boardObj.isPieceUnderThreat(r, c))
                    {
                        return false;
                    }
                }
            }
        }
    }

    if (preCheck)
        return true;
    else
        return false;
}

const char *PawnPiece::toString()
{
    Color color = getColor();
    if (color == White)
    {
        return "\u2659";
    }
    else
    {
        return "\u265F";
    }
}