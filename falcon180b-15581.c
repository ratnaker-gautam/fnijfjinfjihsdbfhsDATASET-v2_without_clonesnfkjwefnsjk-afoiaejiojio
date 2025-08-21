//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define NUM_CELLS (WIDTH * HEIGHT)

int board[NUM_CELLS];
int nextBoard[NUM_CELLS];

void initializeBoard() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CELLS; i++) {
        board[i] = rand() % 2;
    }
}

void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i * WIDTH + j]);
        }
        printf("\n");
    }
}

void nextGeneration() {
    for (int i = 0; i < NUM_CELLS; i++) {
        int neighbors = 0;
        int x = i % WIDTH;
        int y = i / WIDTH;
        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                if (x + j >= 0 && x + j < WIDTH && y + k >= 0 && y + k < HEIGHT) {
                    neighbors += board[(y + k) * WIDTH + (x + j)];
                }
            }
        }
        if (neighbors == 3) {
            nextBoard[i] = 1;
        } else if (neighbors == 2 && board[i] == 1) {
            nextBoard[i] = 1;
        } else if (neighbors > 3) {
            nextBoard[i] = 0;
        } else {
            nextBoard[i] = board[i];
        }
    }
    for (int i = 0; i < NUM_CELLS; i++) {
        board[i] = nextBoard[i];
    }
}

int main() {
    initializeBoard();
    while (1) {
        printBoard();
        nextGeneration();
        printf("\nPress enter to continue\n");
        getchar();
    }
    return 0;
}