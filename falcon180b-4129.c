//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 100
#define COLS 100
#define NEIGHBORS 8

void init_board(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int board[ROWS][COLS], int x, int y) {
    int i, j, count = 0;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < ROWS && y + j >= 0 && y + j < COLS)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

void next_generation(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(board, i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int board[ROWS][COLS];
    init_board(board);

    int num_generations = 0;
    while (1) {
        print_board(board);
        next_generation(board);
        num_generations++;
        if (num_generations == 100) {
            break;
        }
    }

    return 0;
}