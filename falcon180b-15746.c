//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POPULATION_DENSITY 0.5
#define NEIGHBOR_DISTANCE 1
#define GENERATIONS 100

int board[ROWS][COLS];

void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2; // Initialize with random values
        }
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -NEIGHBOR_DISTANCE; i <= NEIGHBOR_DISTANCE; i++) {
        for (int j = -NEIGHBOR_DISTANCE; j <= NEIGHBOR_DISTANCE; j++) {
            int new_x = (x + i) % ROWS;
            int new_y = (y + j) % COLS;
            if (board[new_x][new_y]) {
                count++;
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j]) {
                if (neighbors < 2) {
                    board[i][j] = 0;
                } else if (neighbors > 3) {
                    board[i][j] = 0;
                } else {
                    board[i][j] = 1;
                }
            } else {
                if (neighbors == 3) {
                    board[i][j] = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    for (int i = 0; i < GENERATIONS; i++) {
        print_board();
        next_generation();
    }
    return 0;
}