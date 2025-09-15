# Chess Engine (C++ Project)

A C++ Object-Oriented Chess Engine With Move Validation, Board Display, And Basic Castling/Threat Detection. Designed For Learning And Extension.

## Features

- ♟️ Object-Oriented Design For All Chess Pieces And The Board
- ♟️ Move Validation For Each Piece
- ♟️ Board Display In The Terminal
- ♟️ Basic Castling And Threat Detection
- ⚠️ Queen And Knight Piece Logic Not Yet Implemented
- ⏳ En Passant, Pawn Promotion, And Checkmate Detection (Coming Soon)

---

## Getting Started

### Prerequisites

- C++17 Compatible Compiler (E.g., G++, Clang++) 

---

## Installation & Build

1. Clone Or Download This Repository And Navigate To The Project Folder.
2. Compile All Source Files:

```sh
clang++ -std=c++17 -o chess main.cc ChessBoard.cc ChessPiece.cc BishopPiece.cc RookPiece.cc PawnPiece.cc KingPiece.cc
```

(Add `QueenPiece.cc` And `KnightPiece.cc` If You Implement Them.)

---

## Running The App

```sh
./chess
```

---

## Example Output

```
Initial Board:

  01234567
  --------
0|    ♚   |
1|        |
2|♗       |
3|        |
4|        |
5|        |
6|        |
7|    ♔   |
  --------

Move Bishop From (2,0) To (4,2): Success

  01234567
  --------
0|    ♚   |
1|        |
2|        |
3|        |
4|  ♗     |
5|        |
6|        |
7|    ♔   |
  --------
```

---

## Project Structure

```
chess-cpp/
├── main.cc              # Entry Point And Example Usage
├── ChessBoard.hh/cc     # Board Logic And Management
├── ChessPiece.hh/cc     # Base Class For All Pieces
├── KingPiece.hh/cc      # King Logic
├── BishopPiece.hh/cc    # Bishop Logic
├── RookPiece.hh/cc      # Rook Logic
├── PawnPiece.hh/cc      # Pawn Logic
├── Chess.h              # Enums For Piece Types And Colors
└── README.md            # Project Documentation
```

---

## Technologies Used

- C++17
- Standard Library (STL)

---

## Notes

- This Project Is For Educational Purposes And Does Not Implement All Chess Rules (E.G., En Passant, Promotion, Full Checkmate Detection).
- You Can Extend The Code To Add More Features Or A User Interface.
