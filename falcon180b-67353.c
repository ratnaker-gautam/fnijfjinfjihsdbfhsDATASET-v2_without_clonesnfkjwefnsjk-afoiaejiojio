//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 9
#define COLS 9
#define BOARD_SIZE (ROWS * COLS)
#define MAX_VALUE 9

typedef struct {
    int row;
    int col;
    int value;
} Cell;

Cell board[BOARD_SIZE];

void initBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i].row = -1;
        board[i].col = -1;
        board[i].value = 0;
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i * COLS + j].value);
        }
        printf("\n");
    }
}

int isValid(int row, int col, int value) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i].row == row && board[i].col == col && board[i].value!= 0) {
            return 0;
        }
    }

    int boxRow = row - row % 3;
    int boxCol = col - col % 3;

    for (int i = boxRow; i < boxRow + 3; i++) {
        for (int j = boxCol; j < boxCol + 3; j++) {
            if (board[i * COLS + j].value == value) {
                return 0;
            }
        }
    }

    return 1;
}

void solveBoard() {
    srand(time(NULL));
    int startRow = rand() % ROWS;
    int startCol = rand() % COLS;

    board[startRow * COLS + startCol].row = startRow;
    board[startRow * COLS + startCol].col = startCol;
    board[startRow * COLS + startCol].value = 1;

    int count = 1;
    while (count < BOARD_SIZE) {
        int row, col;
        do {
            row = rand() % ROWS;
            col = rand() % COLS;
        } while (!isValid(row, col, count));

        board[row * COLS + col].row = row;
        board[row * COLS + col].col = col;
        board[row * COLS + col].value = count;

        count++;
    }
}

int main() {
    initBoard();
    solveBoard();
    printBoard();

    return 0;
}