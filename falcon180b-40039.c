//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define BOX_SIZE 3
#define BOX_COUNT (MAX_SIZE / BOX_SIZE)
#define NUM_COUNT (MAX_SIZE * MAX_SIZE)

typedef struct {
    int row;
    int col;
} Point;

typedef struct {
    int val;
    int row;
    int col;
} Cell;

void print_board(Cell board[NUM_COUNT]) {
    int i, j;

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (board[i * MAX_SIZE + j].val == 0)
                printf("_");
            else
                printf("%d", board[i * MAX_SIZE + j].val);
        }
        printf("\n");
    }
}

int is_valid(Cell board[NUM_COUNT], int row, int col, int val) {
    int i, j;

    for (i = 0; i < MAX_SIZE; i++) {
        if (board[i * MAX_SIZE + col].val == val)
            return 0;
    }

    for (i = 0; i < MAX_SIZE; i++) {
        if (board[(row / BOX_SIZE) * BOX_SIZE + i * BOX_SIZE + col / BOX_SIZE].val == val)
            return 0;
    }

    i = (row / BOX_SIZE) * BOX_SIZE;
    j = col / BOX_SIZE;

    for (i = i * BOX_SIZE; i < (i + 1) * BOX_SIZE; i++) {
        for (j = j * BOX_SIZE; j < (j + 1) * BOX_SIZE; j++) {
            if (board[i * MAX_SIZE + j].val == val)
                return 0;
        }
    }

    return 1;
}

void solve_sudoku(Cell board[NUM_COUNT]) {
    int i, j, val, row, col;

    srand(time(NULL));

    for (i = 0; i < NUM_COUNT; i++) {
        do {
            val = rand() % 10;
        } while (!is_valid(board, i / MAX_SIZE, i % MAX_SIZE, val));

        board[i].val = val;
    }

    for (i = 0; i < NUM_COUNT; i++) {
        row = i / MAX_SIZE;
        col = i % MAX_SIZE;

        if (board[i].val == 0) {
            for (j = 1; j <= 9; j++) {
                if (is_valid(board, row, col, j)) {
                    board[i].val = j;
                    break;
                }
            }
        }
    }

    print_board(board);
}

int main() {
    Cell board[NUM_COUNT];

    solve_sudoku(board);

    return 0;
}