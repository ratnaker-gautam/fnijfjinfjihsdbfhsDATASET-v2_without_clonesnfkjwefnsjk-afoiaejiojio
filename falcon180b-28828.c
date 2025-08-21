//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

void init_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int board[SIZE][SIZE]) {
    int new_board[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int alive_neighbours = 0;
            if (i > 0 && board[i - 1][j]) alive_neighbours++;
            if (i < SIZE - 1 && board[i + 1][j]) alive_neighbours++;
            if (j > 0 && board[i][j - 1]) alive_neighbours++;
            if (j < SIZE - 1 && board[i][j + 1]) alive_neighbours++;

            if (board[i][j] == 1) {
                if (alive_neighbours == 2 || alive_neighbours == 3) {
                    new_board[i][j] = 1;
                } else {
                    new_board[i][j] = 0;
                }
            } else {
                if (alive_neighbours == 3) {
                    new_board[i][j] = 1;
                } else {
                    new_board[i][j] = 0;
                }
            }
        }
    }

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    int board[SIZE][SIZE];
    init_board(board);

    while (1) {
        print_board(board);
        next_generation(board);
        sleep(1);
    }

    return 0;
}