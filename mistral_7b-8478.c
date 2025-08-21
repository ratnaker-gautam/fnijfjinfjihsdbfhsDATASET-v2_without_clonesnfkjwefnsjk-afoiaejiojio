//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 9
#define BLOCK_SIZE 3
#define NUMBER_COUNT 9

typedef struct {
    int value;
    int x, y;
} SudokuNumber;

void print_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
            if (j % BLOCK_SIZE == BLOCK_SIZE - 1)
                printf("|");
            if (j < BOARD_SIZE - 1)
                printf(" ");
        }
        if (i % BLOCK_SIZE == BLOCK_SIZE - 1)
            printf("\n");
    }
}

int valid_number(int board[BOARD_SIZE][BOARD_SIZE], int number, int x, int y) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        if (board[i][y] == number)
            return 0;
    }
    for (i = 0; i < BOARD_SIZE; i++) {
        if (board[x][i] == number)
            return 0;
    }
    for (i = x; i < x + BLOCK_SIZE; i++) {
        for (j = y; j < y + BLOCK_SIZE; j++) {
            if (i == x && j == y)
                continue;
            if (board[i][j] == number)
                return 0;
        }
    }
    return 1;
}

int backtrack(int board[BOARD_SIZE][BOARD_SIZE], int row, int col) {
    int i;
    if (row == BOARD_SIZE)
        return 1;

    if (col != BOARD_SIZE) {
        for (i = 1; i <= NUMBER_COUNT; i++) {
            if (valid_number(board, i, row, col)) {
                board[row][col] = i;
                if (backtrack(board, row, col + 1) == 1)
                    return 1;
                board[row][col] = 0;
            }
        }
        return 0;
    }

    if (row != BOARD_SIZE - 1) {
        col = 0;
        if (backtrack(board, row + 1, col) == 1)
            return 1;
    }

    return 0;
}

int main() {
    int board[BOARD_SIZE][BOARD_SIZE] = {0};
    int row, col;
    SudokuNumber numbers[NUMBER_COUNT];
    int i, j;

    srand(time(NULL));

    for (i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        do {
            row = rand() % BOARD_SIZE;
            col = rand() % BOARD_SIZE;
        } while (board[row][col] != 0 || !valid_number(board, i + 1, row, col));

        numbers[i].value = i + 1;
        numbers[i].x = row;
        numbers[i].y = col;
    }

    for (i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        board[numbers[i].x][numbers[i].y] = numbers[i].value;
    }

    printf("Initial Sudoku:\n");
    print_board(board);

    if (backtrack(board, 0, 0)) {
        printf("\nSolved Sudoku:\n");
        print_board(board);
    } else {
        printf("\nNo solution found.\n");
    }

    return 0;
}