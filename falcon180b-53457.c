//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 25
#define MAX_COLS 25
#define MAX_SIZE (MAX_ROWS * MAX_COLS)

#define ALIVE 1
#define DEAD 0

int board[MAX_SIZE];

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        board[i] = rand() % 2;
    }
}

void print_board() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (board[i * MAX_COLS + j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int r = (row + i + MAX_ROWS) % MAX_ROWS;
            int c = (col + j + MAX_COLS) % MAX_COLS;
            if (board[(r * MAX_COLS) + c] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < MAX_SIZE; i++) {
        int row = i / MAX_COLS;
        int col = i % MAX_COLS;
        int neighbors = count_neighbors(row, col);
        if (neighbors < 2) {
            board[i] = DEAD;
        } else if (neighbors > 3) {
            board[i] = DEAD;
        } else {
            board[i] = ALIVE;
        }
    }
}

int main() {
    init_board();
    int iterations = 0;
    while (iterations < 10) {
        print_board();
        next_generation();
        iterations++;
        usleep(100000);
    }
    return 0;
}