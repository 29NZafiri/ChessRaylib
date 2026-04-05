#include "Raylib.h"
#include "Grid.h"

int canSelect(int i, int j, int xIndex, int yIndex, short board[8][8]) { //Could also return _Bool
    return !(board[xIndex][yIndex] & PIECE) || (board[i][j]^board[xIndex][yIndex])&PBLACK;
}

void selectPawn(int i, int j, short board[8][8], const struct IntVector2* enPassant) {
    board[i][j] |= SELECTEDPIECE;
    if (board[i][j] & PBLACK) {
        if (!(board[i][j+1] & PIECE)) {
            board[i][j+1] |= TILESELECTED;
            if (j == 1 && !(board[i][j+2] & PIECE)) board[i][j+2] |= TILESELECTED;
        }

        int left = i+1, right = i-1;

        if ((board[i][j]^board[left][j+1])&PBLACK && board[left][j+1]) board[left][j+1] |= TILESELECTED;

        if (left == enPassant->x && j+1 == enPassant->y) board[left][j+1] |= TILESELECTED;

        if ((board[i][j]^board[right][j+1])&PBLACK && board[right][j+1]) board[right][j+1] |= TILESELECTED;

        if (right == enPassant->x && j+1 == enPassant->y) board[right][j+1] |= TILESELECTED;

    }
    else {
        int left = i-1, right = i+1;
        if (!(board[i][j-1] & PIECE)) {
            board[i][j-1] |= TILESELECTED;
            if (j == 6 && !(board[i][j-2] & PIECE)) board[i][j-2] |= TILESELECTED;
        }

        if (((board[i][j]^board[right][j-1])&PBLACK && board[right][j-1]) ||
            (right == enPassant->x && j-1 == enPassant->y)) board[right][j-1] |= TILESELECTED;
        if (((board[i][j]^board[left][j-1])&PBLACK && board[left][j-1]) ||
            left == enPassant->x && j-1 == enPassant->y) board[left][j-1] |= TILESELECTED;
    }
    board[i][j] |= SELECTEDPIECE;
}

void selectRook(int i, int j, short board[8][8]) {
    board[i][j] |= SELECTEDPIECE;
    int front = j+1;
    while (canSelect(i, j, i, front, board)) {
        if (front > 7) break;
        board[i][front] |= TILESELECTED;
        if (board[i][front] & PIECE) break;
        front++;
    }
    int back = j-1;
    while (canSelect(i, j, i, back, board)) {
        if (back < 0) break;
        board[i][back] |= TILESELECTED;
        if (board[i][back] & PIECE) break;
        back--;
    }
    int left = i-1;
    while (canSelect(i, j, left, j, board)) {
        if (left < 0) break;
        board[left][j] |= TILESELECTED;
        if (board[left][j] & PIECE) break;
        left--;
    }
    int right = i+1;
    while (canSelect(i, j, right, j, board)) {
        if (right > 7) break;
        board[right][j] |= TILESELECTED;
        if (board[right][j] & PIECE) break;
        right++;
    }
}

void selectKnight(int i, int j, short board[8][8]) {
    board[i][j] |= SELECTEDPIECE;

    int iSquare = i + 2; int jSquare = j + 1;
    if (iSquare < 8 && jSquare < 8 && canSelect(i, j, iSquare, jSquare, board)) board[iSquare][jSquare] |= TILESELECTED;

    iSquare = i + 1; jSquare = j + 2;
    if (iSquare < 8 && jSquare < 8 && canSelect(i, j, iSquare, jSquare, board)) board[iSquare][jSquare] |= TILESELECTED;

    iSquare = i - 2; jSquare = j + 1;
    if (iSquare >= 0 && jSquare < 8 && canSelect(i, j, iSquare, jSquare, board)) board[iSquare][jSquare] |= TILESELECTED;

    iSquare = i - 1; jSquare = j + 2;
    if (iSquare >= 0 && jSquare < 8 && canSelect(i, j, iSquare, jSquare, board)) board[iSquare][jSquare] |= TILESELECTED;

    iSquare = i - 1; jSquare = j - 2;
    if (iSquare >= 0 && jSquare >= 0 && canSelect(i, j, iSquare, jSquare, board)) board[iSquare][jSquare] |= TILESELECTED;

    iSquare = i - 2; jSquare = j - 1;
    if (iSquare >= 0 && jSquare >= 0 && canSelect(i, j, iSquare, jSquare, board)) board[iSquare][jSquare] |= TILESELECTED;

    iSquare = i + 2; jSquare = j - 1;
    if (iSquare < 8 && jSquare >= 0 && canSelect(i, j, iSquare, jSquare, board)) board[iSquare][jSquare] |= TILESELECTED;

    iSquare = i + 1; jSquare = j - 2;
    if (iSquare < 8 && jSquare >= 0 && canSelect(i, j, iSquare, jSquare, board)) board[iSquare][jSquare] |= TILESELECTED;
}

void selectBishop(int i, int j, short board[8][8]) {
    board[i][j] |= SELECTEDPIECE;

    int front = j+1;
    int left = i-1;
    int right = i+1;
    int back = j-1;

    while (canSelect(i, j, left, front, board)) {
        if (front > 7 || left < 0) break;
        board[left][front] |= TILESELECTED;
        if (board[left][front] & PIECE) break;
        front++;
        left--;
    }

    front = j+1;

    while (canSelect(i, j, right, front, board)) {
        if (front > 7 || right > 7) break;
        board[right][front] |= TILESELECTED;
        if (board[right][front] & PIECE) break;
        front++;
        right++;
    }

    left = i-1;
    while (canSelect(i, j, left, back, board)) {
        if (back < 0 || left < 0) break;
        board[left][back] |= TILESELECTED;
        if (board[left][back] & PIECE) break;
        back--;
        left--;
    }

    back = j-1;
    right = i+1;
    while (canSelect(i, j, right, back, board)) {
        if (back < 0 || right > 7) break;
        board[right][back] |= TILESELECTED;
        if (board[right][back] & PIECE) break;
        back--;
        right++;
    }

}

void selectKing(int i, int j, short board[8][8]) {
    board[i][j] |= SELECTEDPIECE;

    for (int x = i + 1; x >= i - 1; x--) for (int y = j + 1; y >= j - 1; y--) {
        if (x > 7 || x < 0 || y > 7 || y < 0 || !canSelect(i, j, x, y, board)) continue;
        board[x][y] |= TILESELECTED;
    }
}

void selectQueen(int i, int j, short board[8][8]) {
    selectBishop(i, j, board);
    selectRook(i, j, board);
}