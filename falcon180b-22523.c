//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 40
#define CELL_SIZE 2
#define BOARD_SIZE (WIDTH / CELL_SIZE)
#define NUM_CELLS (BOARD_SIZE * HEIGHT)

typedef enum {
    DEAD = 0,
    ALIVE = 1
} Cell;

Cell board[NUM_CELLS];

void initBoard() {
    for (int i = 0; i < NUM_CELLS; i++) {
        board[i] = DEAD;
    }
}

void printBoard() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if ((x / CELL_SIZE) % BOARD_SIZE == 0 && (y / CELL_SIZE) % BOARD_SIZE == 0) {
                printf("+--");
            } else if ((x / CELL_SIZE) % BOARD_SIZE == 0) {
                printf("+");
            } else if ((y / CELL_SIZE) % BOARD_SIZE == 0) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    Cell newBoard[NUM_CELLS];
    int aliveNeighbours;

    for (int i = 0; i < NUM_CELLS; i++) {
        aliveNeighbours = 0;

        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                int neighbourIndex = i + j * BOARD_SIZE + k * WIDTH;

                if (neighbourIndex >= 0 && neighbourIndex < NUM_CELLS) {
                    if (board[neighbourIndex] == ALIVE) {
                        aliveNeighbours++;
                    }
                }
            }
        }

        if (board[i] == ALIVE && (aliveNeighbours == 2 || aliveNeighbours == 3)) {
            newBoard[i] = ALIVE;
        } else if (board[i] == DEAD && aliveNeighbours == 3) {
            newBoard[i] = ALIVE;
        } else {
            newBoard[i] = DEAD;
        }
    }

    for (int i = 0; i < NUM_CELLS; i++) {
        board[i] = newBoard[i];
    }
}

int main() {
    srand(time(NULL));

    initBoard();

    for (int i = 0; i < 10; i++) {
        printBoard();
        nextGeneration();
    }

    return 0;
}