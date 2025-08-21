//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define SIZE 100
#define NUM_ITER 10

int board[SIZE][SIZE];
int next_board[SIZE][SIZE];

void init_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int live_neighbours = 0;

            if (i > 0 && board[i-1][j] == 1)
                live_neighbours++;

            if (i < SIZE-1 && board[i+1][j] == 1)
                live_neighbours++;

            if (j > 0 && board[i][j-1] == 1)
                live_neighbours++;

            if (j < SIZE-1 && board[i][j+1] == 1)
                live_neighbours++;

            if (live_neighbours == 3) {
                next_board[i][j] = 1;
            } else if (live_neighbours == 2) {
                next_board[i][j] = board[i][j];
            } else {
                next_board[i][j] = 0;
            }
        }
    }
}

int main() {
    init_board();

    for (int i = 0; i < NUM_ITER; i++) {
        print_board();
        next_generation();
    }

    return 0;
}