//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int alive;
    int num_neighbors;
} cell;

void print_board(int board[8][8]) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%3d", board[i][j]);
        }
        printf("\n");
    }
}

void game_of_life(int board[8][8], int iterations) {
    int new_board[8][8];
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            new_board[i][j] = board[i][j];
        }
    }

    for (int iter = 0; iter < iterations; iter++) {
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                int neighbors = count_neighbors(board, i, j);
                if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                    new_board[i][j] = 0;
                } else if (board[i][j] == 0 && neighbors == 3) {
                    new_board[i][j] = 1;
                }
            }
        }
        memcpy(board, new_board, 64);
    }
}

int count_neighbors(int board[8][8], int i, int j) {
    int neighbors = 0;
    if (i > 0 && j > 0) {
        neighbors += board[i - 1][j - 1];
    }
    if (i > 0) {
        neighbors += board[i - 1][j];
    }
    if (i > 0 && j < 7) {
        neighbors += board[i - 1][j + 1];
    }
    if (j > 0) {
        neighbors += board[i][j - 1];
    }
    if (j < 7) {
        neighbors += board[i][j + 1];
    }
    if (i < 7 && j > 0) {
        neighbors += board[i + 1][j - 1];
    }
    if (i < 7) {
        neighbors += board[i + 1][j];
    }
    if (i < 7 && j < 7) {
        neighbors += board[i + 1][j + 1];
    }
    return neighbors;
}

int main() {
    int board[8][8] = {
        {0, 1, 1, 0, 0, 0, 0, 0},
        {0, 1, 0, 1, 1, 0, 0, 0},
        {0, 0, 1, 1, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 0, 0, 0},
        {0, 0, 1, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 1, 1, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 1, 0, 0}
    };

    int iterations = 10;

    printf("Initial board:\n");
    print_board(board);

    game_of_life(board, iterations);

    printf("\nAfter %d iterations:\n", iterations);
    print_board(board);

    return 0;
}