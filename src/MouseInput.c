#include <raylib.h>

#include "Grid.h"

void decideMove(short piece, int xIndex, int yIndex, short board[8][8]) {
    switch(piece & 7) {
        case PAWN: selectPawn(xIndex, yIndex, board); break;
        case ROOK: selectRook(xIndex, yIndex, board); break;
        case KNIGHT: selectKnight(xIndex, yIndex, board); break;
        case BISHOP: selectBishop(xIndex, yIndex, board); break;
        case QUEEN: selectQueen(xIndex, yIndex, board); break;
        case KING: selectKing(xIndex, yIndex, board); break;
        default: break;
    }
}

void checkForMouse(int squareSize, short board[8][8], unsigned* counter) {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return;
    Vector2 fltMousePos = GetMousePosition();
    struct IntVector2 mousePos = {(int)fltMousePos.x, (int)fltMousePos.y};
    int xIndex = (mousePos.x - 20) / (squareSize + 20);
    int yIndex = (mousePos.y - 20) / (squareSize + 20);
    if (xIndex >= 0 && xIndex < 8 && yIndex >= 0 && yIndex < 8) {
        int squareStartX = 20 + (xIndex * (squareSize + 20));
        int squareStartY = 20 + (yIndex * (squareSize + 20));
        if (mousePos.x >= squareStartX && mousePos.x <= squareStartX + squareSize &&
            mousePos.y >= squareStartY && mousePos.y <= squareStartY + squareSize) {

            if (board[xIndex][yIndex] & TILESELECTED) {
                int pieceX = 8;
                int pieceY = 8;
                for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++)
                    if (board[i][j] & SELECTEDPIECE) {
                        pieceX = i;
                        pieceY = j;
                    }
                if (pieceX > 7 || pieceY > 7) return;
                board[xIndex][yIndex] = board[pieceX][pieceY];
                board[pieceX][pieceY]= 0;
                if ((board[xIndex][yIndex] & 7) == PAWN && (yIndex == 0 || yIndex == 7)) {
                    board[xIndex][yIndex] &= ~7;
                    board[xIndex][yIndex] += QUEEN;
                }
                (*counter)++;
                for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) board[i][j] &= TILESELECTED-1;
                return;
            }

            for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) board[i][j] &= TILESELECTED-1;

            short piece = board[xIndex][yIndex];
            if (*counter % 2 && piece & PBLACK) decideMove(piece, xIndex, yIndex, board);
            if (!(*counter % 2) && !(piece & PBLACK)) decideMove(piece, xIndex, yIndex, board);

        }
    }
}