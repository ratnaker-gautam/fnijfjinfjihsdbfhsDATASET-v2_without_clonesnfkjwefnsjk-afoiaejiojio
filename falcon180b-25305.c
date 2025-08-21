//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 50
#define MAX_COLS 50
#define MAX_CELLS (MAX_ROWS * MAX_COLS)
#define MAX_NEIGHBORS 9

typedef struct {
    int row;
    int col;
} Cell;

void init_board(Cell board[MAX_CELLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i * MAX_COLS + j].row = i;
            board[i * MAX_COLS + j].col = j;
        }
    }
}

int count_neighbors(Cell board[MAX_CELLS], int row, int col) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i + row) >= 0 && (i + row) < MAX_ROWS &&
                (j + col) >= 0 && (j + col) < MAX_COLS) {
                count += board[(i + row) * MAX_COLS + (j + col)].row;
            }
        }
    }
    return count;
}

void next_generation(Cell board[MAX_CELLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            int neighbors = count_neighbors(board, i, j);
            if (neighbors < 2) {
                board[i * MAX_COLS + j].row = 0;
            } else if (neighbors > 3) {
                board[i * MAX_COLS + j].row = 0;
            } else {
                board[i * MAX_COLS + j].row = 1;
            }
        }
    }
}

void print_board(Cell board[MAX_CELLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (board[i * MAX_COLS + j].row == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Cell board[MAX_CELLS];
    init_board(board);
    srand(time(NULL));
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i * MAX_COLS + j].row = rand() % 2;
        }
    }
    int generation = 0;
    while (1) {
        printf("Generation %d:\n", generation);
        print_board(board);
        next_generation(board);
        generation++;
        if (generation > 1000) {
            break;
        }
    }
    return 0;
}