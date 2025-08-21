//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define NEIGHBOR_COUNT 8

void init_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int board[SIZE][SIZE], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < SIZE && y + j >= 0 && y + j < SIZE)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

void next_generation(int board[SIZE][SIZE]) {
    int new_board[SIZE][SIZE];
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            int neighbors = count_neighbors(board, i, j);
            if (neighbors == 2 || neighbors == 3) {
                new_board[i][j] = 1;
            } else if (neighbors == 3 && board[i][j] == 1) {
                new_board[i][j] = 0;
            } else {
                new_board[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    init_board(board);
    int iterations = 0;
    while (1) {
        print_board(board);
        ++iterations;
        next_generation(board);
        if (iterations == 100) {
            break;
        }
    }
    return 0;
}