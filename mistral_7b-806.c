//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 9
#define WIDTH (SIZE * SIZE + SIZE - 1)

typedef struct {
    int value;
    bool is_visited;
} Cell;

void print_board(Cell board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; ++i) {
        for (j = 0; j < SIZE; ++j) {
            if (j > 0) printf(" | ");
            if (board[i][j].is_visited) printf("%d ", board[i][j].value);
            else printf("._ ");
        }
        if (i < SIZE - 1) printf("\n---");
        for (j = 0; j < SIZE; ++j) printf("---");
        printf("\n");
    }
}

bool is_valid_move(Cell board[SIZE][SIZE], int row, int col, int value) {
    int box_x = row - row % 3, box_y = col - col % 3;

    for (int i = 0; i < SIZE; ++i) {
        if (board[row][i].value == value ||
            board[i][col].value == value) return false;
    }

    for (int i = box_x; i < box_x + 3; ++i) {
        for (int j = box_y; j < box_y + 3; ++j) {
            if (i != row && j != col && board[i][j].value == value) return false;
        }
    }

    return true;
}

bool sudoku_solver(Cell board[SIZE][SIZE], int row, int col) {
    if (row == SIZE) return true;

    if (col == SIZE) return sudoku_solver(board, row + 1, 0);

    if (board[row][col].value != 0) return sudoku_solver(board, row, col + 1);

    for (int value = 1; value <= SIZE; ++value) {
        if (is_valid_move(board, row, col, value)) {
            board[row][col].value = value;
            if (sudoku_solver(board, row, col + 1)) return true;
            board[row][col].value = 0;
        }
    }

    return false;
}

int main() {
    srand(time(NULL));

    Cell board[SIZE][SIZE];

    int i, j;
    for (i = 0; i < SIZE; ++i) {
        for (j = 0; j < SIZE; ++j) {
            board[i][j].is_visited = false;
            if (rand() % 10 < 3) board[i][j].value = rand() % (SIZE + 1);
        }
    }

    printf("Randomly generated Sudoku:\n");
    print_board(board);

    if (sudoku_solver(board, 0, 0)) {
        printf("Sudoku solved!\n");
        print_board(board);
    } else {
        printf("No solution found for this Sudoku.\n");
    }

    return 0;
}