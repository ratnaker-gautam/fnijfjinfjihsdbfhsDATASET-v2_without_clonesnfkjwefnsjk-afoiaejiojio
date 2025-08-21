//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 9
#define INVALID -1

int* solveSudoku(int* board, int row, int col, int* rowCnt, int* colCnt, int* blockCnt, int* blockRow, int* blockCol) {
    int* temp = malloc(MAX_SIZE * sizeof(int));
    if (temp == NULL) {
        fprintf(stderr, "Failed to allocate memory for temp\n");
        return NULL;
    }

    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        temp[i] = INVALID;
    }

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (board[i * MAX_SIZE + j] == INVALID) {
                if (solveSudoku(board, i, j, rowCnt, colCnt, blockCnt, blockRow, blockCol)) {
                    board[i * MAX_SIZE + j] = i + 1;
                    return temp;
                }
            }
        }
    }

    free(temp);
    return NULL;
}

void printBoard(int* board, int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if (board[i * size + j]!= INVALID) {
                printf("%d ", board[i * size + j]);
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    int board[MAX_SIZE * MAX_SIZE] = {0};
    int rowCnt[MAX_SIZE] = {0};
    int colCnt[MAX_SIZE] = {0};
    int blockCnt[MAX_SIZE] = {0};
    int blockRow[MAX_SIZE] = {0};
    int blockCol[MAX_SIZE] = {0};

    int* temp = solveSudoku(board, 0, 0, rowCnt, colCnt, blockCnt, blockRow, blockCol);
    if (temp!= NULL) {
        printf("Sudoku solved!\n");
        printBoard(board, MAX_SIZE);
    } else {
        printf("Failed to solve Sudoku\n");
    }

    return 0;
}