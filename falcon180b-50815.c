//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_NUM 9
#define MAX_TRIES 10000

void print_board(int board[MAX_SIZE][MAX_SIZE]) {
    int i, j;

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int board[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    int i, j;

    for (i = 0; i < MAX_SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }

    for (i = 0; i < MAX_SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }

    for (i = row - row % 3; i < row + row % 3; i++) {
        for (j = col - col % 3; j < col + col % 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

void fill_board(int board[MAX_SIZE][MAX_SIZE]) {
    int i, j;

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

int main() {
    int board[MAX_SIZE][MAX_SIZE];
    int i, j, k, num;

    srand(time(NULL));

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            num = rand() % MAX_NUM + 1;

            if (is_valid(board, i, j, num)) {
                board[i][j] = num;
            }
        }
    }

    printf("Sudoku Board:\n");
    print_board(board);

    return 0;
}