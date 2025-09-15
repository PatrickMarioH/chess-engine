#include "ChessBoard.hh"
#include "PawnPiece.hh"
#include "RookPiece.hh"
#include "BishopPiece.hh"
#include "KingPiece.hh"
#include <iostream>

using Student::ChessBoard;

ChessBoard::ChessBoard(int numRow, int numCol)
{
    board.resize(numRow);
    for (auto &row : board)
    {
        row.resize(numCol, nullptr);
    }
    numRows = numRow;
    numCols = numCol;
}

ChessBoard::ChessBoard(const ChessBoard &other)
{
    this->board.resize(other.numRows);
    for (auto &row : this->board)
    {
        row.resize(other.numCols, nullptr);
    }
    this->numCols = other.numCols;
    this->numRows = other.numRows;
    this->turn = other.turn;
    const std::vector<std::vector<ChessPiece *>> &otherBoard = other.board;
    for (int row = 0; row < other.numRows; row++)
    {
        for (int column = 0; column < other.numCols; column++)
        {
            if (otherBoard[row][column] != nullptr)
            {
                createChessPiece(otherBoard[row][column]->getColor(),
                                 otherBoard[row][column]->getType(),
                                 otherBoard[row][column]->getRow(),
                                 otherBoard[row][column]->getColumn());
            }
            else
            {
                board[row][column] = nullptr;
            }
        }
    }
}

void ChessBoard::createChessPiece(Color col, Type ty, int startRow,
                                  int startColumn)
{
    if (board.at(startRow).at(startColumn) != nullptr)
    {
        delete board.at(startRow).at(startColumn);
    }
    ChessBoard &boardRef = *this;
    if (ty == Pawn)
    {
        board.at(startRow).at(startColumn) =
            new PawnPiece(boardRef, col, startRow, startColumn);
    }
    else if (ty == Rook)
    {
        board[startRow][startColumn] =
            new RookPiece(boardRef, col, startRow, startColumn);
        if (startRow == 0 && startColumn == 7 && col == Black)
        {
            BKR = true;
        }
        else if (startRow == 0 && startColumn == 0 && col == Black)
        {
            BKL = true;
        }
        if (startRow == 7 && startColumn == 7 && col == White)
        {
            WKR = true;
        }
        else if (startRow == 7 && startColumn == 0 && col == White)
        {
            WKL = true;
        }
    }
    else if (ty == Bishop)
    {
        board[startRow][startColumn] =
            new BishopPiece(boardRef, col, startRow, startColumn);
    }
    else if (ty == King)
    {
        board[startRow][startColumn] =
            new KingPiece(boardRef, col, startRow, startColumn);
    }
}

bool ChessBoard::isValidMove(int fromRow, int fromColumn, int toRow,
                             int toColumn)
{
    if ((fromRow == toRow) && (fromColumn == toColumn))
    {
        return false;
    }
    if ((fromRow < 0) || (fromColumn < 0) || (fromRow >= numRows) ||
        (fromColumn >= numCols))
    {
        return false;
    }
    if ((toRow < 0) || (toColumn < 0) || (toRow >= numRows) || (toColumn >= numCols))
    {
        return false;
    }
    if (board.at(fromRow).at(fromColumn) == nullptr)
    {
        return false;
    }
    if (board.at(toRow).at(toColumn) != nullptr)
    {
        if (board.at(fromRow).at(fromColumn)->getColor() ==
            board.at(toRow).at(toColumn)->getColor())
        {
            return false;
        }
    }
    ChessPiece *piece = getPiece(fromRow, fromColumn);
    if (!piece->canMoveToLocation(toRow, toColumn))
    {
        return false;
    }
    return true;
}

bool ChessBoard::movePiece(int fromRow, int fromColumn, int toRow,
                           int toColumn)
{
    if (!isValidMove(fromRow, fromColumn, toRow, toColumn))
    {
        return false;
    }
    if (board.at(fromRow).at(fromColumn)->getColor() != turn)
    {
        return false;
    }
    if (turn == White)
    {
        turn = Black;
    }
    else
    {
        turn = White;
    }
    if (board.at(toRow).at(toColumn) != nullptr)
    {
        delete board.at(toRow).at(toColumn);
    }
    ChessPiece *piece = getPiece(fromRow, fromColumn);
    if (piece->getType() == King)
    {
        if ((fromRow == 0) && (fromColumn == 4) && (toRow == 0) && (toColumn == 6) &&
            (piece->getColor() == Black))
        {
            board.at(fromRow).at(fromColumn) = nullptr;
            piece->setPosition(toRow, toColumn);
            board.at(toRow).at(toColumn) = piece;
            ChessPiece *pieceRook = getPiece(0, 7);
            board.at(0).at(7) = nullptr;
            pieceRook->setPosition(0, 5);
            board.at(0).at(5) = pieceRook;
            BKR = false;
            BKL = false;
            return true;
        }
        if ((fromRow == 0) && (fromColumn == 4) && (toRow == 0) && (toColumn == 2) &&
            (piece->getColor() == Black))
        {
            board.at(fromRow).at(fromColumn) = nullptr;
            piece->setPosition(toRow, toColumn);
            board.at(toRow).at(toColumn) = piece;
            ChessPiece *pieceRook = getPiece(0, 0);
            board.at(0).at(0) = nullptr;
            pieceRook->setPosition(0, 3);
            board.at(0).at(3) = pieceRook;
            BKR = false;
            BKL = false;
            return true;
        }
        if ((fromRow == 7) && (fromColumn == 4) && (toRow == 7) && (toColumn == 6) &&
            (piece->getColor() == White))
        {
            board.at(fromRow).at(fromColumn) = nullptr;
            piece->setPosition(toRow, toColumn);
            board.at(toRow).at(toColumn) = piece;
            ChessPiece *pieceRook = getPiece(7, 7);
            board.at(7).at(7) = nullptr;
            pieceRook->setPosition(7, 5);
            board.at(7).at(5) = pieceRook;
            WKR = false;
            WKL = false;
            return true;
        }
        if ((fromRow == 7) && (fromColumn == 4) && (toRow == 7) && (toColumn == 2) &&
            (piece->getColor() == White))
        {
            board.at(fromRow).at(fromColumn) = nullptr;
            piece->setPosition(toRow, toColumn);
            board.at(toRow).at(toColumn) = piece;
            ChessPiece *pieceRook = getPiece(7, 0);
            board.at(7).at(0) = nullptr;
            pieceRook->setPosition(7, 3);
            board.at(7).at(3) = pieceRook;
            WKR = false;
            WKL = false;
            return true;
        }
    }
    if (piece->getColor() == White)
    {
        WKR = false;
        WKL = false;
    }
    else
    {
        BKR = false;
        BKL = false;
    }
    if ((fromRow == 0) && (fromColumn == 7) && (piece->getType() == Rook) &&
        (piece->getColor() == Black))
        BKR = false;
    else if ((fromRow == 0) && (fromColumn == 0) && (piece->getType() == Rook) &&
             (piece->getColor() == Black))
        BKL = false;
    if ((fromRow == 7) && (fromColumn == 7) && (piece->getType() == Rook) &&
        (piece->getColor() == White))
        WKR = false;
    else if ((fromRow == 7) && (fromColumn == 0) && (piece->getType() == Rook) &&
             (piece->getColor() == White))
        WKL = false;
    board.at(fromRow).at(fromColumn) = nullptr;
    piece->setPosition(toRow, toColumn);
    board.at(toRow).at(toColumn) = piece;
    return true;
}

bool ChessBoard::movePieceUnCondit(int fromRow, int fromColumn, int toRow,
                                   int toColumn)
{
    if (board.at(toRow).at(toColumn) != nullptr)
    {
        delete board.at(toRow).at(toColumn);
    }
    ChessPiece *piece = getPiece(fromRow, fromColumn);
    board.at(fromRow).at(fromColumn) = nullptr;
    piece->setPosition(toRow, toColumn);
    board.at(toRow).at(toColumn) = piece;
    return true;
}

bool ChessBoard::isPieceUnderThreat(int row, int column)
{
    if (board[row][column] == nullptr)
    {
        return false;
    }
    Color pColor = board.at(row).at(column)->getColor();
    bool kingCheck = false;
    bool pawnCheck = false;
    for (int N = row - 1; N >= 0; N--)
    {
        if (board[N][column] != nullptr)
        {
            if ((N == row - 1) && (board.at(N).at(column)->getType() == King) &&
                (board.at(N).at(column)->getColor() != pColor))
                kingCheck = true;
            if ((board.at(N).at(column)->getType() == Rook &&
                 (board.at(N).at(column)->getColor() != pColor)) ||
                kingCheck)
                return true;
            break;
        }
    }
    for (int NE_row = row - 1, NE_col = column + 1;
         (NE_row >= 0) && (NE_col < numCols); NE_row--, NE_col++)
    {
        if (board.at(NE_row).at(NE_col) != nullptr)
        {
            if ((NE_row == row - 1) && (NE_col == column + 1) &&
                (board.at(NE_row).at(NE_col)->getType() == Pawn) &&
                (board.at(NE_row).at(NE_col)->getColor() != pColor) &&
                (pColor == White))
                pawnCheck = true;
            if ((NE_row == row - 1) && (NE_col == column + 1) &&
                (board.at(NE_row).at(NE_col)->getType() == King) &&
                (board.at(NE_row).at(NE_col)->getColor() != pColor))
                kingCheck = true;
            if ((board.at(NE_row).at(NE_col)->getType() == Bishop &&
                 (board.at(NE_row).at(NE_col)->getColor() != pColor)) ||
                kingCheck || pawnCheck)
                return true;
            break;
        }
    }
    for (int E = column + 1; E < numCols; E++)
    {
        if (board.at(row).at(E) != nullptr)
        {
            if ((E == column + 1) && (board.at(row).at(E)->getType() == King) &&
                (board.at(row).at(E)->getColor() != pColor))
                kingCheck = true;
            if ((board.at(row).at(E)->getType() == Rook &&
                 (board.at(row).at(E)->getColor() != pColor)) ||
                kingCheck)
                return true;
            break;
        }
    }
    for (int SE_row = row + 1, SE_col = column + 1;
         (SE_row < numRows) && (SE_col < numCols); SE_row++, SE_col++)
    {
        if (board.at(SE_row).at(SE_col) != nullptr)
        {
            if ((SE_row == row + 1) && (SE_col == column + 1) &&
                (board.at(SE_row).at(SE_col)->getType() == Pawn) &&
                (board.at(SE_row).at(SE_col)->getColor() != pColor) &&
                (pColor == Black))
                pawnCheck = true;
            if ((SE_row == row + 1) && (SE_col == column + 1) &&
                (board.at(SE_row).at(SE_col)->getType() == King) &&
                (board.at(SE_row).at(SE_col)->getColor() != pColor))
                kingCheck = true;
            if ((board.at(SE_row).at(SE_col)->getType() == Bishop &&
                 (board.at(SE_row).at(SE_col)->getColor() != pColor)) ||
                kingCheck || pawnCheck)
                return true;
            break;
        }
    }
    for (int S = row + 1; S < numRows; S++)
    {
        if (board.at(S).at(column) != nullptr)
        {
            if ((S == row + 1) && (board.at(S).at(column)->getType() == King) &&
                (board.at(S).at(column)->getColor() != pColor))
                kingCheck = true;
            if ((board.at(S).at(column)->getType() == Rook &&
                 (board.at(S).at(column)->getColor() != pColor)) ||
                kingCheck)
                return true;
            break;
        }
    }
    for (int SW_row = row + 1, SW_col = column - 1;
         (SW_row < numRows) && (SW_col >= 0); SW_row++, SW_col--)
    {
        if (board.at(SW_row).at(SW_col) != nullptr)
        {
            if ((SW_row == row + 1) && (SW_col == column - 1) &&
                (board.at(SW_row).at(SW_col)->getType() == Pawn) &&
                (board.at(SW_row).at(SW_col)->getColor() != pColor) &&
                (pColor == Black))
                pawnCheck = true;
            if ((SW_row == row + 1) && (SW_col == column - 1) &&
                (board.at(SW_row).at(SW_col)->getType() == King) &&
                (board.at(SW_row).at(SW_col)->getColor() != pColor))
                kingCheck = true;
            if ((board.at(SW_row).at(SW_col)->getType() == Bishop &&
                 (board.at(SW_row).at(SW_col)->getColor() != pColor)) ||
                kingCheck || pawnCheck)
                return true;
            break;
        }
    }
    for (int W = column - 1; W >= 0; W--)
    {
        if (board.at(row).at(W) != nullptr)
        {
            if ((W == column - 1) && (board.at(row).at(W)->getType() == King) &&
                (board.at(row).at(W)->getColor() != pColor))
                kingCheck = true;
            if ((board.at(row).at(W)->getType() == Rook &&
                 (board.at(row).at(W)->getColor() != pColor)) ||
                kingCheck)
                return true;
            break;
        }
    }
    for (int NW_row = row - 1, NW_col = column - 1;
         (NW_row >= 0) && (NW_col >= 0); NW_row--, NW_col--)
    {
        if (board.at(NW_row).at(NW_col) != nullptr)
        {
            if ((NW_row == row - 1) && (NW_col == column - 1) &&
                (board.at(NW_row).at(NW_col)->getType() == Pawn) &&
                (board.at(NW_row).at(NW_col)->getColor() != pColor) &&
                (pColor == White))
                pawnCheck = true;
            if ((NW_row == row - 1) && (NW_col == column - 1) &&
                (board.at(NW_row).at(NW_col)->getType() == King) &&
                (board.at(NW_row).at(NW_col)->getColor() != pColor))
                kingCheck = true;
            if ((board.at(NW_row).at(NW_col)->getType() == Bishop &&
                 (board.at(NW_row).at(NW_col)->getColor() != pColor)) ||
                kingCheck || pawnCheck)
                return true;
            break;
        }
    }
    return false;
}

std::ostringstream ChessBoard::displayBoard()
{
    std::ostringstream outputString;
    outputString << "  ";
    for (int i = 0; i < numCols; i++)
    {
        outputString << i;
    }
    outputString << std::endl
                 << "  ";
    for (int i = 0; i < numCols; i++)
    {
        outputString << "-";
    }
    outputString << std::endl;
    for (int row = 0; row < numRows; row++)
    {
        outputString << row << "|";
        for (int column = 0; column < numCols; column++)
        {
            ChessPiece *piece = board.at(row).at(column);
            outputString << (piece == nullptr ? " " : piece->toString());
        }
        outputString << "|" << std::endl;
    }
    outputString << "  ";
    for (int i = 0; i < numCols; i++)
    {
        outputString << "-";
    }
    outputString << std::endl
                 << std::endl;
    return outputString;
}

ChessBoard::~ChessBoard()
{
    for (int row = 0; row < numRows; row++)
    {
        for (int column = 0; column < numCols; column++)
        {
            if (board[row][column] != nullptr)
                delete board[row][column];
        }
    }
}
