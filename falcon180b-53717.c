//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

typedef struct {
    int row;
    int col;
} Cell;

void print_board(int board[SIZE][SIZE]) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void generate_board(int board[SIZE][SIZE]) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }
}

int is_valid(int board[SIZE][SIZE], int row, int col, int num) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }

    for (i = 0; i < SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }

    i = (row / 3) * 3;
    j = (col / 3) * 3;

    for (int k = i; k < i + 3; k++) {
        for (int l = j; l < j + 3; l++) {
            if (board[k][l] == num) {
                return 0;
            }
        }
    }

    return 1;
}

void solve_sudoku(int board[SIZE][SIZE]) {
    int i, j, num, count = 0;

    while (count < 81) {
        i = rand() % SIZE;
        j = rand() % SIZE;

        if (board[i][j] == 0) {
            num = rand() % 9 + 1;

            if (is_valid(board, i, j, num)) {
                board[i][j] = num;
                count++;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int board[SIZE][SIZE];

    generate_board(board);

    printf("Before:\n");
    print_board(board);

    solve_sudoku(board);

    printf("\nAfter:\n");
    print_board(board);

    return 0;
}