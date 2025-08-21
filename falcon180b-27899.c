//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MIN_VALUE 1
#define MAX_VALUE 9

typedef struct {
    int value;
    int row;
    int col;
} Cell;

typedef struct {
    Cell cells[MAX_SIZE][MAX_SIZE];
} Board;

void generateBoard(Board* board) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board->cells[i][j].value = MIN_VALUE + rand() % (MAX_VALUE - MIN_VALUE + 1);
        }
    }
}

void printBoard(Board* board) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board->cells[i][j].value);
        }
        printf("\n");
    }
}

int isValid(Board* board, int row, int col, int value) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if ((i == row && j == col) || (i == col && j == row)) {
                continue;
            }
            if (board->cells[i][j].value == value) {
                return 0;
            }
        }
    }
    return 1;
}

int solve(Board* board) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (board->cells[i][j].value == 0) {
                int value = MIN_VALUE;
                while (value <= MAX_VALUE &&!isValid(board, i, j, value)) {
                    value++;
                }
                if (value > MAX_VALUE) {
                    return 0;
                }
                board->cells[i][j].value = value;
            }
        }
    }
    return 1;
}

int main() {
    Board board;
    generateBoard(&board);
    printBoard(&board);
    if (solve(&board)) {
        printf("Sudoku solved!\n");
    } else {
        printf("Sudoku unsolvable.\n");
    }
    return 0;
}