//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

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
            printf("%d", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int board[ROWS][COLS], int new_board[ROWS][COLS]) {
    int i, j, k, count = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            if (i > 0 && board[i-1][j] == 1) count++;
            if (i < ROWS-1 && board[i+1][j] == 1) count++;
            if (j > 0 && board[i][j-1] == 1) count++;
            if (j < COLS-1 && board[i][j+1] == 1) count++;

            if (board[i][j] == 1 && count < 2) {
                new_board[i][j] = 0;
            } else if (board[i][j] == 1 && count == 2 || count == 3) {
                new_board[i][j] = 1;
            } else if (board[i][j] == 0 && count == 3) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int board[ROWS][COLS], new_board[ROWS][COLS];

    init_board(board);
    print_board(board);

    int generations = 0;
    while (1) {
        next_generation(board, new_board);
        print_board(new_board);
        if (memcmp(board, new_board, sizeof(board)) == 0) {
            printf("Game over after %d generations.\n", generations);
            break;
        }
        memcpy(board, new_board, sizeof(board));
        generations++;
    }

    return 0;
}