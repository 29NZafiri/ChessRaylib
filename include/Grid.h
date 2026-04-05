#ifndef CHESS_GRID_H
#define CHESS_GRID_H

struct IntVector2 {
    int x;
    int y;
};

enum Pieces {
    ROOK = 1,
    KNIGHT = 2,
    BISHOP = 3,
    KING = 4,
    QUEEN = 5,
    PAWN = 6,
    PIECE = 7,
    // Shorthand for checking what piece is on the tile
    HASNOTMOVED = 8,
    HASMOVED = 0,
    //Fourth bit shows whether a piece has moved
    PWHITE = 0,
    PBLACK = 16,
    //Fifth bit holds color info
    TILESELECTED = 32,
    //Sixth bit for coloring squares the piece can move to
    SELECTEDPIECE = 64
    //Seventh bit for coloring the square the piece is on when selected
};

void initializeBoard(short board[8][8]);

void drawBack(struct IntVector2 size);
void drawGrid(int squareSize, short board[8][8]);

void drawRook(int xIndex, int yIndex, int squareSize, Color color);
void drawKnight(int xIndex, int yIndex, int squareSize, Color color);
void drawBishop(int xIndex, int yIndex, int squareSize, Color color);
void drawQueen(int xIndex, int yIndex, int squareSize, Color color);
void drawKing(int xIndex, int yIndex, int squareSize, Color color);
void drawPawn(int xIndex, int yIndex, int squareSize, Color color);
void drawPieces(int squareSize, short board[8][8]);

void selectPawn(int i, int j, short board[8][8], const struct IntVector2* enPassant);
void selectRook(int i, int j, short board[8][8]);
void selectKnight(int i, int j, short board[8][8]);
void selectBishop(int i, int j, short board[8][8]);
void selectKing(int i, int j, short board[8][8]);
void selectQueen(int i, int j, short board[8][8]);

#endif //CHESS_GRID_H