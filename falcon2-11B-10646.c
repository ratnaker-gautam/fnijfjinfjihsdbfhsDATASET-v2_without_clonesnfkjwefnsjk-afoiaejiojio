//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10

void print_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%2d ", board[i][j]);
        }
        printf("\n");
    }
}

void randomize_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % 2 == 0? 1 : 0;
        }
    }
}

void evolve_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    int new_board[BOARD_SIZE][BOARD_SIZE];

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int alive_neighbors = 0;

            for (int k = -1; k <= 1; k += 2) {
                for (int l = -1; l <= 1; l += 2) {
                    int x = i + k;
                    int y = j + l;

                    if (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE) {
                        alive_neighbors += board[x][y];
                    }
                }
            }

            if (board[i][j] == 1 && alive_neighbors < 2 || board[i][j] == 0 && alive_neighbors == 3) {
                new_board[i][j] = 0;
            } else if (board[i][j] == 1 && alive_neighbors == 2 || board[i][j] == 0 && alive_neighbors == 3) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = board[i][j];
            }
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];

    srand(time(NULL));
    randomize_board(board);

    printf("Initial board:\n");
    print_board(board);

    int iterations = 100;

    for (int i = 0; i < iterations; i++) {
        printf("\nIteration %d:\n", i + 1);
        print_board(board);
        evolve_board(board);
    }

    return 0;
}