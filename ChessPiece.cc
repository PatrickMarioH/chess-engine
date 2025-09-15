#include "ChessPiece.hh"
#include <iostream>

using Student::ChessBoard;
using Student::ChessPiece;

ChessPiece::ChessPiece(ChessBoard &board, Color color, int row, int column)
    : board(board), color(color), row(row), column(column)
{
}

Color ChessPiece::getColor()
{
    return color;
}

int ChessPiece::getRow()
{
    return row;
}

int ChessPiece::getColumn()
{
    return column;
}

void ChessPiece::setPosition(int _row, int _column)
{
    row = _row;
    column = _column;
}

bool ChessPiece::canMoveToLocation(int toRow, int toColumn)
{
    return true;
}

ChessPiece::~ChessPiece()
{
}