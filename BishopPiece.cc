#include "ChessPiece.hh"
#include "ChessBoard.hh"
#include "BishopPiece.hh"
#include <iostream>

using Student::BishopPiece;
using Student::ChessBoard;
using Student::ChessPiece;

BishopPiece::BishopPiece(ChessBoard &board, Color color, int row, int column)
    : ChessPiece(board, color, row, column)
{
    ty = Bishop;
}

bool BishopPiece::canMoveToLocation(int toRow, int toColumn)
{
    int currRow = getRow();
    int currCol = getColumn();

    if ((toRow == currRow) && (toColumn == currCol))
    {
        return false;
    }

    if ((abs(toRow - currRow)) != (abs(toColumn - currCol)))
    {
        return false;
    }

    int rowDirection = (toRow > currRow) ? 1 : -1;
    int colDirection = (toColumn > currCol) ? 1 : -1;
    int checkRow = currRow + rowDirection;
    int checkCol = currCol + colDirection;

    while ((checkRow != toRow) && (checkCol != toColumn))
    {
        if (getBoardRef().getPiece(checkRow, checkCol) != nullptr)
        {
            return false;
        }
        checkRow += rowDirection;
        checkCol += colDirection;
    }

    bool preCheck = false;
    if (getBoardRef().getPiece(toRow, toColumn) == nullptr ||
        (getBoardRef().getPiece(toRow, toColumn)->getColor() != getColor()))
    {
        preCheck = true;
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
                if ((boardObj.getPiece(r, c)->getType() == King) &&
                    (boardObj.getPiece(r, c)->getColor() == getColor()))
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

    return false;
}

const char *BishopPiece::toString()
{
    Color color = getColor();
    if (color == White)
    {
        return "\u2657";
    }
    else
    {
        return "\u265D";
    }
}