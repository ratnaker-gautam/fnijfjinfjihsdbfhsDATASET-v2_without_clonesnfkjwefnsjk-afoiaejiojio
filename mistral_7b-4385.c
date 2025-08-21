//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 9
#define BLOCK_SIZE 3

int board[SIZE][SIZE];
bool visited[SIZE][SIZE];
int row, col, num, rstart, cstart, count;

void printBoard() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf(i == SIZE / 2 && j == SIZE / 2 ? " %d " : "%2d ", board[i][j]);
            if (j == SIZE - 1)
                printf("\n");
            else
                printf("|");
        }
    }
}

bool isValid(int row, int col, int num) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == num || board[i][col] == num)
            return false;
    }

    int boxRow = row - row % BLOCK_SIZE, boxCol = col - col % BLOCK_SIZE;
    for (i = boxRow; i < boxRow + BLOCK_SIZE; i++) {
        for (int j = boxCol; j < boxCol + BLOCK_SIZE; j++) {
            if (board[i][j] == num)
                return false;
        }
    }
    return true;
}

bool solveSudoku(int row, int col) {
    if (row == SIZE)
        return true;

    if (col == SIZE) {
        row++;
        col = 0;
    }

    if (board[row][col] != 0) {
        return solveSudoku(row, col + 1);
    }

    for (num = 1; num <= SIZE; num++) {
        if (isValid(row, col, num)) {
            board[row][col] = num;
            if (solveSudoku(row, col + 1))
                return true;
            else {
                board[row][col] = 0;
            }
        }
    }
    return false;
}

int main() {
    int i, j;
    srand(time(NULL));

    memset(board, 0, sizeof(board));

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (rand() % 10 < 3) {
                row = i;
                col = j;
                num = rand() % (SIZE - 1) + 1;
                while (!isValid(row, col, num)) {
                    num = rand() % (SIZE - 1) + 1;
                }
                board[row][col] = num;
            }
        }
    }

    printf("Before Solving:\n");
    printBoard();

    solveSudoku(0, 0);

    printf("\nAfter Solving:\n");
    printBoard();

    return 0;
}