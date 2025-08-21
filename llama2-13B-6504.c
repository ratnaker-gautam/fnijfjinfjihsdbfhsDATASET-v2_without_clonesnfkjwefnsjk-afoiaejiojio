//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    int x;
    int y;
    int size;
    int alive;
} Cell;

typedef struct {
    Cell cells[WIDTH * HEIGHT];
} GameBoard;

void initGameBoard(GameBoard *board);
void drawGameBoard(GameBoard *board);
void updateGameBoard(GameBoard *board);

int main() {
    GameBoard board;

    initGameBoard(&board);

    while (1) {
        updateGameBoard(&board);
        drawGameBoard(&board);
        printf("Press enter to continue...");
        getchar();
    }

    return 0;
}

void initGameBoard(GameBoard *board) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            board->cells[i * HEIGHT + j].x = i * 10;
            board->cells[i * HEIGHT + j].y = j * 10;
            board->cells[i * HEIGHT + j].size = 10;
            board->cells[i * HEIGHT + j].alive = 1;
        }
    }
}

void drawGameBoard(GameBoard *board) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (board->cells[i * HEIGHT + j].alive) {
                printf("O ");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void updateGameBoard(GameBoard *board) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int numNeighbors = 0;

            // Check north neighbors
            if (i > 0 && board->cells[i - 1 * HEIGHT + j].alive) {
                numNeighbors++;
            }

            // Check south neighbors
            if (i < WIDTH - 1 && board->cells[i + 1 * HEIGHT + j].alive) {
                numNeighbors++;
            }

            // Check west neighbors
            if (j > 0 && board->cells[i * HEIGHT + j - 1].alive) {
                numNeighbors++;
            }

            // Check east neighbors
            if (j < HEIGHT - 1 && board->cells[i * HEIGHT + j + 1].alive) {
                numNeighbors++;
            }

            board->cells[i * HEIGHT + j].alive = (numNeighbors >= 2) ? 1 : 0;
        }
    }
}