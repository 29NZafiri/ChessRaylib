#include "raylib.h"
#include "../include/Grid.h"

void setNotMoved(short board[8][8]);

void initializeBoard(short board[8][8]) {
    for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) board[i][j] = 0;
    board[0][0] = ROOK + PBLACK;
    board[1][0] = KNIGHT + PBLACK;
    board[2][0] = BISHOP + PBLACK;
    board[3][0] = QUEEN + PBLACK;
    board[4][0] = KING + PBLACK;
    board[5][0] = BISHOP + PBLACK;
    board[6][0] = KNIGHT + PBLACK;
    board[7][0] = ROOK + PBLACK;
    for (int i = 0; i < 8; i++) board[i][1] = PAWN + PBLACK;

    board[0][7] = ROOK + PWHITE;
    board[1][7] = KNIGHT + PWHITE;
    board[2][7] = BISHOP + PWHITE;
    board[3][7] = QUEEN + PWHITE;
    board[4][7] = KING + PWHITE;
    board[5][7] = BISHOP + PWHITE;
    board[6][7] = KNIGHT + PWHITE;
    board[7][7] = ROOK + PWHITE;
    for (int i = 0; i < 8; i++) board[i][6] = PAWN + PWHITE;
    setNotMoved(board);
}

// void initializeBoard(short board[8][8]) { //for testing
//     for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) board[i][j] = 0;
//     board[3][1] = ROOK + PBLACK;
//     board[3][6] = KNIGHT + PWHITE;
//     board[3][4] = KING + PWHITE;
//     setNotMoved(board);
// }

void setNotMoved(short board[8][8]) { //For when people change default configurations of pieces
    for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) if (board[i][j] & PIECE) board[i][j] |= HASNOTMOVED;
}

void drawBack(struct IntVector2 size) {
    DrawRectangle(0, 0, size.x, size.y, (Color){50, 50, 50, 255});
}

int squareIsSelected(int i, int j, struct IntVector2 selectedSquare) { //Could also return _Bool
    return i == selectedSquare.x && j == selectedSquare.y;
}

void drawGrid(int squareSize, short board[8][8]){
    for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) {
        Color color = BROWN;
        if ((i+j)%2) color = DARKBROWN;
        if (board[i][j] & TILESELECTED) color = GREEN;
        if (board[i][j] & SELECTEDPIECE) color = BLUE;
        DrawRectangle(20+(squareSize+20)*i, 20+(squareSize+20)*j, squareSize, squareSize, color);
    }
}

void drawBody(int xIndex, int yIndex, int squareSize, Color color) {
    DrawRectangle(20+(squareSize+20)*xIndex+squareSize/4,
        20+(squareSize+20)*yIndex+squareSize-squareSize/4,
        squareSize/2,
        squareSize/4,
        color);
    DrawRectangle(20+(squareSize+20)*xIndex+squareSize/2-squareSize/6,
        20+(squareSize+20)*yIndex+squareSize/4,
        squareSize/3,
        squareSize-squareSize/4,
        color);
}

void drawRook(int xIndex, int yIndex, int squareSize, Color color) {
    drawBody(xIndex, yIndex, squareSize, color);
    DrawRectangle(20+(squareSize+20)*xIndex+squareSize/4, 20+(squareSize+20)*yIndex+squareSize/4, squareSize/2, squareSize/4, color);
    //Prongs
    DrawRectangle(20+(squareSize+20)*xIndex+squareSize/4, 20+(squareSize+20)*yIndex+squareSize/8, squareSize/8, squareSize/4, color);
    DrawRectangle(20+(squareSize+20)*xIndex+squareSize/4+squareSize/4-squareSize/16, 20+(squareSize+20)*yIndex+squareSize/8, squareSize/8, squareSize/4, color);
    DrawRectangle(20+(squareSize+20)*xIndex+squareSize/4+squareSize/2-squareSize/8, 20+(squareSize+20)*yIndex+squareSize/8, squareSize/8, squareSize/4, color);
}

void drawKnight(int xIndex, int yIndex, int squareSize, Color color) {
    drawBody(xIndex, yIndex, squareSize, color);
    DrawRectangle(20+(squareSize+20)*xIndex+squareSize/6, 20+(squareSize+20)*yIndex+squareSize/4, squareSize/2, squareSize/4, color);
    DrawRectangle(20+(squareSize+20)*xIndex+squareSize/6, 20+(squareSize+20)*yIndex+squareSize/2, squareSize/8, squareSize/8, color);
}

void drawBishop(int xIndex, int yIndex, int squareSize, Color color) {
    drawBody(xIndex, yIndex, squareSize, color);
    DrawPoly((Vector2){20.0f+(float)(squareSize+20)*(float)xIndex+(float)squareSize/2, 20.0f+(float)(squareSize+20)*(float)yIndex+(float)squareSize/4},
        3, (float)squareSize/4, 30, color);
}

void drawQueen(int xIndex, int yIndex, int squareSize, Color color) {
    drawBody(xIndex, yIndex, squareSize, color);
    DrawPoly((Vector2){20.0f+(float)(squareSize+20)*(float)xIndex+(float)squareSize/2, 20.0f+(float)(squareSize+20)*(float)yIndex+(float)squareSize/4},
        3, 3*(float)squareSize/8, 90, color);
}

void drawKing(int xIndex, int yIndex, int squareSize, Color color) {
    drawBody(xIndex, yIndex, squareSize, color);
    DrawRectangle(20+(squareSize+20)*xIndex+squareSize/4, 20+(squareSize+20)*yIndex+squareSize/4, squareSize/2, squareSize/4, color);
    //Crown top
    DrawRectangle(20+(squareSize+20)*xIndex+squareSize/2-squareSize/8, 20+(squareSize+20)*yIndex+squareSize/8, squareSize/4, squareSize/4, color);
    DrawRectangle(20+(squareSize+20)*xIndex+squareSize/4+squareSize/4-squareSize/16, 20+(squareSize+20)*yIndex+squareSize/16, squareSize/8, squareSize/4, color);
}

void drawPawn(int xIndex, int yIndex, int squareSize, Color color) {
    DrawRectangle(20+(squareSize+20)*xIndex+squareSize/4,
        20+(squareSize+20)*yIndex+squareSize-squareSize/4,
        squareSize/2,
        squareSize/4,
        color);
    DrawRectangle(20+(squareSize+20)*xIndex+squareSize/2-squareSize/6,
        20+(squareSize+20)*yIndex+squareSize/4,
        squareSize/3,
        squareSize-squareSize/2,
        color);
    DrawCircle(20+(squareSize+20)*xIndex+squareSize/2, 20+(squareSize+20)*yIndex+3*squareSize/8,
        4*(float)squareSize/20, color);
}

void drawPieces(int squareSize, short board[8][8]) {
    for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) {
        Color color = {240, 240, 240, 255};
        if (board[i][j] & PBLACK) color = BLACK;
        switch (board[i][j] & PIECE) {
            case PAWN: drawPawn(i, j, squareSize, color); break;
            case KNIGHT: drawKnight(i, j, squareSize, color); break;
            case BISHOP: drawBishop(i, j, squareSize, color); break;
            case KING: drawKing(i, j, squareSize, color); break;
            case ROOK: drawRook(i, j, squareSize, color); break;
            case QUEEN: drawQueen(i, j, squareSize, color); break;
            default: break;
        }
    }
}