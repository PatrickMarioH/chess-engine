#include "ChessBoard.hh"
#include "ChessPiece.hh"
#include "RookPiece.hh"
#include <iostream>

using Student::ChessBoard;
using Student::ChessPiece;
using Student::RookPiece;

RookPiece::RookPiece(ChessBoard &board, Color color, int row, int column)
    : ChessPiece(board, color, row, column)
{
    ty = Rook;
}

const char *RookPiece::toString()
{
    return (getColor() == White) ? "\u2656" : "\u265C";
}

bool RookPiece::canMoveToLocation(int toRow, int toColumn)
{
    std::vector<std::vector<ChessPiece *>> cBoard = getBoardRef().getBoard();
    int rowSize = getBoardRef().getNumRows();
    int columnSize = getBoardRef().getNumCols();
    int fromRow = getRow();
    int fromColumn = getColumn();
    int rowCompare = 0;
    int columnCompare = 0;

    if (fromRow < toRow)
        rowCompare = 1;
    else if (fromRow > toRow)
        rowCompare = -1;
    else
        rowCompare = 0;

    if (fromColumn < toColumn)
        columnCompare = 1;
    else if (fromColumn > toColumn)
        columnCompare = -1;
    else
        columnCompare = 0;

    if (columnCompare && rowCompare != 0)
        return false;

    ChessBoard boardObj(getBoardRef());

    bool preCheck = false;

    for (int row = fromRow + rowCompare, column = fromColumn + columnCompare;
         (column >= 0) && (row >= 0) && (row < rowSize) && (column < columnSize);
         row = row + rowCompare, column = column + columnCompare)
    {
        if (cBoard.at(row).at(column) != nullptr)
        {
            if ((row == toRow) && (column == toColumn))
            {
                preCheck = true;
                break;
            }
            else
            {
                preCheck = false;
                break;
            }
        }
        if ((row == toRow) && (column == toColumn))
        {
            preCheck = true;
            break;
        }
    }

    if (preCheck)
    {
        boardObj.movePieceUnCondit(fromRow, fromColumn, toRow, toColumn);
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
