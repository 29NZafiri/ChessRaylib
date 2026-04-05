#ifndef CHESS_MOUSEINPUT_H
#define CHESS_MOUSEINPUT_H
#include "Grid.h"

void checkForMouse(int squareSize, short board[8][8], unsigned* counter, struct IntVector2* enPassant);

#endif //CHESS_MOUSEINPUT_H