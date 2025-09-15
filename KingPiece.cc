#include "ChessPiece.hh"
#include "ChessBoard.hh"
#include "KingPiece.hh"
#include <iostream>

using Student::ChessBoard;
using Student::ChessPiece;
using Student::KingPiece;

KingPiece::KingPiece(ChessBoard &board, Color color, int row, int column)
    : ChessPiece(board, color, row, column)
{
    ty = King;
}

const char *KingPiece::toString()
{
    return (getColor() == White) ? "\u2654" : "\u265A";
}

bool KingPiece::canMoveToLocation(int toRow, int toColumn)
{

    int currRow = getRow();
    int currCol = getColumn();

    ChessBoard boardObj(getBoardRef());

    if ((toRow == currRow) && (toColumn == currCol))
    {
        return false;
    }

    if (getBoardRef().getPiece(toRow, toColumn) != nullptr)
    {
        if (getBoardRef().getPiece(toRow, toColumn)->getColor() == getColor())
        {
            return false;
        }
    }

    if (boardObj.BKR && (getColor() == Black) && (toRow == 0) && toColumn == 6 &&
        (currRow == 0) && (currCol == 4))
    {
        if (boardObj.getPiece(0, 5) == nullptr &&
            (boardObj.getPiece(0, 6) == nullptr))
        {
            if (boardObj.isPieceUnderThreat(0, 4))
                return false;
            boardObj.movePieceUnCondit(currRow, currCol, 0, 5);
            if (boardObj.isPieceUnderThreat(0, 5))
                return false;
            boardObj.movePieceUnCondit(0, 5, 0, 6);
            if (boardObj.isPieceUnderThreat(0, 6))
                return false;

            return true;
        }
    }

    if (boardObj.BKL && (getColor() == Black) && (toRow == 0) && toColumn == 2 &&
        (currRow == 0) && (currCol == 4))
    {
        if (boardObj.getPiece(0, 1) == nullptr &&
            (boardObj.getPiece(0, 2) == nullptr) &&
            (boardObj.getPiece(0, 3) == nullptr))
        {
            if (boardObj.isPieceUnderThreat(0, 4))
                return false;
            boardObj.movePieceUnCondit(currRow, currCol, 0, 3);
            if (boardObj.isPieceUnderThreat(0, 3))
                return false;
            boardObj.movePieceUnCondit(0, 3, 0, 2);
            if (boardObj.isPieceUnderThreat(0, 2))
                return false;

            return true;
        }
    }

    if (boardObj.WKR && (getColor() == White) && (toRow == 7) && toColumn == 6 &&
        (currRow == 7) && (currCol == 4))
    {
        if (boardObj.getPiece(7, 5) == nullptr &&
            (boardObj.getPiece(7, 6) == nullptr))
        {
            if (boardObj.isPieceUnderThreat(7, 4))
                return false;
            boardObj.movePieceUnCondit(currRow, currCol, 7, 5);
            if (boardObj.isPieceUnderThreat(7, 5))
                return false;
            boardObj.movePieceUnCondit(7, 5, 7, 6);
            if (boardObj.isPieceUnderThreat(7, 6))
                return false;

            return true;
        }
    }

    if (boardObj.WKL && (getColor() == White) && (toRow == 7) && toColumn == 2 &&
        (currRow == 7) && (currCol == 4))
    {
        if (boardObj.getPiece(7, 1) == nullptr &&
            (boardObj.getPiece(7, 2) == nullptr) &&
            (boardObj.getPiece(7, 3) == nullptr))
        {
            if (boardObj.isPieceUnderThreat(7, 4))
                return false;
            boardObj.movePieceUnCondit(currRow, currCol, 7, 3);
            if (boardObj.isPieceUnderThreat(7, 3))
                return false;
            boardObj.movePieceUnCondit(7, 3, 7, 2);
            if (boardObj.isPieceUnderThreat(7, 2))
                return false;

            return true;
        }
    }

    if ((abs(toRow - currRow) > 1) || (abs(toColumn - currCol) > 1))
    {
        return false;
    }

    boardObj.movePieceUnCondit(currRow, currCol, toRow, toColumn);

    int N = toRow - 1;
    if (N >= 0)
    {
        if (boardObj.getPiece(N, toColumn) != nullptr)
        {
            if (boardObj.getPiece(N, toColumn)->getType() == King)
            {
                return false;
            }
        }
    }

    int NE_row = toRow - 1;
    int NE_col = toColumn + 1;
    if ((NE_row >= 0) & (NE_col < boardObj.getNumCols()))
    {
        if (boardObj.getPiece(NE_row, NE_col) != nullptr)
        {
            if (boardObj.getPiece(NE_row, NE_col)->getType() == King)
            {
                return false;
            }
        }
    }

    int E = toColumn + 1;
    if (E < boardObj.getNumCols())
    {
        if (boardObj.getPiece(toRow, E) != nullptr)
        {
            if (boardObj.getPiece(toRow, E)->getType() == King)
            {
                return false;
            }
        }
    }

    int SE_row = toRow + 1;
    int SE_col = toColumn + 1;
    if ((SE_row < boardObj.getNumRows()) & (SE_col < boardObj.getNumCols()))
    {
        if (boardObj.getPiece(SE_row, SE_col) != nullptr)
        {
            if (boardObj.getPiece(SE_row, SE_col)->getType() == King)
            {
                return false;
            }
        }
    }

    int S = toRow + 1;
    if (S < boardObj.getNumRows())
    {
        if (boardObj.getPiece(S, toColumn) != nullptr)
        {
            if (boardObj.getPiece(S, toColumn)->getType() == King)
            {
                return false;
            }
        }
    }

    int SW_row = toRow + 1;
    int SW_col = toColumn - 1;
    if ((SW_row < boardObj.getNumRows()) & (SW_col >= 0))
    {
        if (boardObj.getPiece(SW_row, SW_col) != nullptr)
        {
            if (boardObj.getPiece(SW_row, SW_col)->getType() == King)
            {
                return false;
            }
        }
    }

    int W = toColumn - 1;
    if (W >= 0)
    {
        if (boardObj.getPiece(toRow, W) != nullptr)
        {
            if (boardObj.getPiece(toRow, W)->getType() == King)
            {
                return false;
            }
        }
    }

    int NW_row = toRow - 1;
    int NW_col = toColumn - 1;
    if ((NW_row >= 0) & (NW_col >= 0))
    {
        if (boardObj.getPiece(NW_row, NW_col) != nullptr)
        {
            if (boardObj.getPiece(NW_row, NW_col)->getType() == King)
            {
                return false;
            }
        }
    }

    if (boardObj.isPieceUnderThreat(toRow, toColumn))
    {
        return false;
    }

    return true;
}