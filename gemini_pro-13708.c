//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 9

typedef struct {
    int value;
    int possibilities[BOARD_SIZE];
    int num_possibilities;
} Cell;

typedef struct {
    Cell cells[BOARD_SIZE][BOARD_SIZE];
} Board;

static void print_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board->cells[i][j].value);
        }
        printf("\n");
    }
}

static int is_valid_move(Board *board, int row, int col, int value) {
    // Check if the value is already present in the row
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board->cells[row][i].value == value) {
            return 0;
        }
    }

    // Check if the value is already present in the column
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board->cells[i][col].value == value) {
            return 0;
        }
    }

    // Check if the value is already present in the 3x3 box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (board->cells[i][j].value == value) {
                return 0;
            }
        }
    }

    return 1;
}

static int solve_sudoku(Board *board) {
    // Iterate over all the cells
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // If the cell is already filled, skip it
            if (board->cells[i][j].value != 0) {
                continue;
            }

            // Generate a list of possible values for the cell
            int possibilities[BOARD_SIZE];
            int num_possibilities = 0;
            for (int k = 1; k <= BOARD_SIZE; k++) {
                if (is_valid_move(board, i, j, k)) {
                    possibilities[num_possibilities++] = k;
                }
            }

            // If there are no possible values for the cell, the board is invalid
            if (num_possibilities == 0) {
                return 0;
            }

            // Assign the first possible value to the cell
            board->cells[i][j].value = possibilities[0];
            board->cells[i][j].num_possibilities = num_possibilities;
            memcpy(board->cells[i][j].possibilities, possibilities, sizeof(int) * num_possibilities);

            // Recursively solve the rest of the board
            if (!solve_sudoku(board)) {
                // If the recursive call fails, reset the cell to its original state
                board->cells[i][j].value = 0;
                board->cells[i][j].num_possibilities = 0;
                memset(board->cells[i][j].possibilities, 0, sizeof(int) * BOARD_SIZE);
                return 0;
            }
        }
    }

    // If all the cells have been filled, the board is solved
    return 1;
}

int main() {
    // Create a new Sudoku board
    Board board;
    memset(&board, 0, sizeof(Board));

    // Initialize the board with the given values
    board.cells[0][0].value = 5;
    board.cells[0][1].value = 3;
    board.cells[0][4].value = 7;
    board.cells[1][0].value = 6;
    board.cells[1][3].value = 1;
    board.cells[1][4].value = 9;
    board.cells[1][5].value = 5;
    board.cells[2][1].value = 9;
    board.cells[2][2].value = 8;
    board.cells[2][7].value = 6;
    board.cells[3][0].value = 8;
    board.cells[3][4].value = 6;
    board.cells[3][8].value = 3;
    board.cells[4][0].value = 4;
    board.cells[4][3].value = 8;
    board.cells[4][5].value = 3;
    board.cells[4][8].value = 1;
    board.cells[5][0].value = 7;
    board.cells[5][4].value = 2;
    board.cells[5][8].value = 6;
    board.cells[6][1].value = 6;
    board.cells[6][6].value = 2;
    board.cells[6][7].value = 8;
    board.cells[7][3].value = 4;
    board.cells[7][4].value = 1;
    board.cells[7][5].value = 9;
    board.cells[7][8].value = 5;
    board.cells[8][4].value = 8;
    board.cells[8][7].value = 7;
    board.cells[8][8].value = 9;

    // Print the initial board
    printf("Initial board:\n");
    print_board(&board);

    // Solve the Sudoku board
    if (solve_sudoku(&board)) {
        // Print the solved board
        printf("\nSolved board:\n");
        print_board(&board);
    } else {
        printf("\nThe board is unsolvable.\n");
    }

    return 0;
}