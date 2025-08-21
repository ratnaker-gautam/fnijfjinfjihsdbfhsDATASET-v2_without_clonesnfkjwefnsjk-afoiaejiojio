//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define BOARD_SIZE 9
#define BLOCK_SIZE 3

typedef struct {
    int grid[BOARD_SIZE][BOARD_SIZE];
    int pivot_x, pivot_y;
} SudokuBoard;

bool is_valid(SudokuBoard board, int number, int row, int col) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board.grid[row][i] == number) {
            return false;
        }
        if (board.grid[i][col] == number) {
            return false;
        }
    }

    int box_x = col / BLOCK_SIZE;
    int box_y = row / BLOCK_SIZE;

    for (int i = box_y * BLOCK_SIZE; i < box_y * BLOCK_SIZE + BLOCK_SIZE; i++) {
        for (int j = box_x * BLOCK_SIZE; j < box_x * BLOCK_SIZE + BLOCK_SIZE; j++) {
            if (board.grid[i][j] == number) {
                return false;
            }
        }
    }

    return true;
}

void print_board(SudokuBoard board) {
    printf("---------------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d  ", board.grid[i][j]);
            if (j % BLOCK_SIZE == BLOCK_SIZE - 1) {
                printf("| ");
            }
        }
        printf("\n");
        if (i % BLOCK_SIZE == BLOCK_SIZE - 1) {
            printf("---------------------\n");
        }
    }
}

bool solve_sudoku(SudokuBoard *board) {
    int empty_cell_x, empty_cell_y;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->grid[i][j] == 0) {
                empty_cell_x = i;
                empty_cell_y = j;
                break;
            }
        }
        if (empty_cell_x != -1) {
            break;
        }
    }

    if (empty_cell_x == -1) {
        return true;
    }

    for (int number = 1; number <= BOARD_SIZE; number++) {
        if (is_valid(*board, number, empty_cell_x, empty_cell_y)) {
            board->grid[empty_cell_x][empty_cell_y] = number;
            if (solve_sudoku(board)) {
                return true;
            }
            board->grid[empty_cell_x][empty_cell_y] = 0;
        }
    }

    return false;
}

int main() {
    SudokuBoard board;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.grid[i][j] = 0;
        }
    }

    int random_x, random_y;

    srand(time(NULL));

    for (int i = 0; i < 3 * BOARD_SIZE; i++) {
        do {
            random_x = rand() % BOARD_SIZE;
            random_y = rand() % BOARD_SIZE;
        } while (board.grid[random_x][random_y] != 0);

        board.grid[random_x][random_y] = rand() % BOARD_SIZE + 1;
    }

    print_board(board);

    bool solved = solve_sudoku(&board);

    if (solved) {
        printf("\nSudoku Solved!\n");
        print_board(board);
    } else {
        printf("\nCould not solve Sudoku.\n");
    }

    return 0;
}