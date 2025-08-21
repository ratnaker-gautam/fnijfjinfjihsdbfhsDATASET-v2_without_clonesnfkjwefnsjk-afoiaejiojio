//Code Llama-13B DATASET v1.0 Category: Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define EMPTY_CELL 0

typedef struct {
    int row;
    int col;
} Coordinate;

typedef struct {
    int row;
    int col;
    int value;
} Cell;

void print_board(Cell board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", board[i][j].value);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Cell board[MAX_ROWS][MAX_COLS];
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j].row = i;
            board[i][j].col = j;
            board[i][j].value = EMPTY_CELL;
        }
    }

    Coordinate empty_cell = {0, 0};
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (board[i][j].value == EMPTY_CELL) {
                empty_cell.row = i;
                empty_cell.col = j;
                break;
            }
        }
    }

    while (empty_cell.row != -1 && empty_cell.col != -1) {
        int rand_value = rand() % 2;
        if (rand_value == 0) {
            board[empty_cell.row][empty_cell.col].value = 1;
        } else {
            board[empty_cell.row][empty_cell.col].value = 2;
        }
        print_board(board);

        empty_cell.row = -1;
        empty_cell.col = -1;
        for (int i = 0; i < MAX_ROWS; i++) {
            for (int j = 0; j < MAX_COLS; j++) {
                if (board[i][j].value == EMPTY_CELL) {
                    empty_cell.row = i;
                    empty_cell.col = j;
                    break;
                }
            }
        }
    }

    return 0;
}