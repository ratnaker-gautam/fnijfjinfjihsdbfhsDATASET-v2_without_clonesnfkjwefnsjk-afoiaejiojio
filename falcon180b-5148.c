//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define BOARD_SIZE (WIDTH * HEIGHT)

int board[BOARD_SIZE]; // Initialize the board

void init() {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i * WIDTH + j] = rand() % 2;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", board[i * WIDTH + j]);
        }
        printf("\n");
    }
}

void nextGeneration() {
    int i, j;
    int count = 0;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int neighbors = 0;
            if (i > 0 && board[(i - 1) * WIDTH + j] == 1) {
                neighbors++;
            }
            if (i < HEIGHT - 1 && board[(i + 1) * WIDTH + j] == 1) {
                neighbors++;
            }
            if (j > 0 && board[i * WIDTH + (j - 1)] == 1) {
                neighbors++;
            }
            if (j < WIDTH - 1 && board[i * WIDTH + (j + 1)] == 1) {
                neighbors++;
            }
            if (neighbors == 3 || neighbors == 4) {
                board[i * WIDTH + j] = 1;
            } else if (neighbors < 2 || neighbors > 4) {
                board[i * WIDTH + j] = 0;
            }
        }
    }
}

int main() {
    init();
    int generations = 0;
    while (1) {
        printBoard();
        nextGeneration();
        generations++;
        if (generations == 100) {
            break;
        }
    }
    return 0;
}