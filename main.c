#include <raylib.h>

#include "include/MouseInput.h"
#include "include/Grid.h"


int main(void) {
    struct IntVector2 size = {980, 980};
    InitWindow(size.x, size.y, "Chess");
    SetTargetFPS(144);
    short board[8][8];
    struct IntVector2 enPassant = {8, 8};
    initializeBoard(board);
    unsigned counter = 0;
    while (!WindowShouldClose()) {
        int squareSize = 100;
        BeginDrawing();
        ClearBackground(RAYWHITE);
        checkForMouse(squareSize, board, &counter, &enPassant);
        drawBack(size);
        drawGrid(squareSize, board);
        drawPieces(squareSize, board);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}