//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 50
#define HEIGHT 50
#define NEIGHBORS 8

typedef enum {
    ALIVE,
    DEAD
} CellState;

typedef struct {
    int x;
    int y;
    CellState state;
} Cell;

Cell board[WIDTH][HEIGHT];

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j].state = rand() % 2 == 0? ALIVE : DEAD;
        }
    }
}

void printBoard() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (board[i][j].state == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(x + i + WIDTH) % WIDTH][(y + j + HEIGHT) % HEIGHT].state == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void nextGeneration() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j].state == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    board[i][j].state = DEAD;
                }
            } else {
                if (neighbors == 3) {
                    board[i][j].state = ALIVE;
                }
            }
        }
    }
}

int main() {
    initBoard();
    while (1) {
        printBoard();
        nextGeneration();
        usleep(100000); // 100ms delay
    }
    return 0;
}