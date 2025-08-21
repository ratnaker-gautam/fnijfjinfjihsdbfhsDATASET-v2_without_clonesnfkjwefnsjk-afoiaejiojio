//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 9
#define EMPTY_CELL 0

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int num_filled_cells;
} Board;

// Prototypes
void print_board(Board *board);
int is_valid_move(Board *board, Position pos, int value);
void solve_sudoku(Board *board);
int is_solved(Board *board);

int main() {
    // Create a new board
    Board board;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.board[i][j] = EMPTY_CELL;
        }
    }

    // Read the input board from the user
    printf("Enter the Sudoku board (0 for empty cells):\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            scanf("%d", &board.board[i][j]);
            if (board.board[i][j] != EMPTY_CELL) {
                board.num_filled_cells++;
            }
        }
    }

    // Print the input board
    printf("\nInput board:\n");
    print_board(&board);

    // Solve the Sudoku board
    solve_sudoku(&board);

    // Print the solved board
    printf("\nSolved board:\n");
    print_board(&board);

    return 0;
}

void print_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board->board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(Board *board, Position pos, int value) {
    // Check if the value is already present in the row
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board->board[pos.row][i] == value) {
            return 0;
        }
    }

    // Check if the value is already present in the column
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board->board[i][pos.col] == value) {
            return 0;
        }
    }

    // Check if the value is already present in the 3x3 box
    int box_row_start = (pos.row / 3) * 3;
    int box_col_start = (pos.col / 3) * 3;
    for (int i = box_row_start; i < box_row_start + 3; i++) {
        for (int j = box_col_start; j < box_col_start + 3; j++) {
            if (board->board[i][j] == value) {
                return 0;
            }
        }
    }

    // If all the checks pass, then the move is valid
    return 1;
}

void solve_sudoku(Board *board) {
    // If the board is already solved, then return
    if (is_solved(board)) {
        return;
    }

    // Find the next empty cell
    Position empty_cell;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j] == EMPTY_CELL) {
                empty_cell.row = i;
                empty_cell.col = j;
                break;
            }
        }
    }

    // Try all possible values for the empty cell
    for (int value = 1; value <= BOARD_SIZE; value++) {
        // Check if the value is valid for the empty cell
        if (is_valid_move(board, empty_cell, value)) {
            // If the value is valid, then set the cell to that value
            board->board[empty_cell.row][empty_cell.col] = value;
            board->num_filled_cells++;

            // Recursively solve the rest of the board
            solve_sudoku(board);

            // If the board is still not solved, then reset the cell to empty
            if (!is_solved(board)) {
                board->board[empty_cell.row][empty_cell.col] = EMPTY_CELL;
                board->num_filled_cells--;
            }
        }
    }
}

int is_solved(Board *board) {
    // Check if all the cells are filled
    if (board->num_filled_cells != BOARD_SIZE * BOARD_SIZE) {
        return 0;
    }

    // Check if there are any duplicate values in the rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        int values[BOARD_SIZE] = {0};
        for (int j = 0; j < BOARD_SIZE; j++) {
            int value = board->board[i][j];
            if (values[value - 1] == 1) {
                return 0;
            }
            values[value - 1] = 1;
        }
    }

    // Check if there are any duplicate values in the columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        int values[BOARD_SIZE] = {0};
        for (int j = 0; j < BOARD_SIZE; j++) {
            int value = board->board[j][i];
            if (values[value - 1] == 1) {
                return 0;
            }
            values[value - 1] = 1;
        }
    }

    // Check if there are any duplicate values in the 3x3 boxes
    for (int i = 0; i < BOARD_SIZE; i += 3) {
        for (int j = 0; j < BOARD_SIZE; j += 3) {
            int values[BOARD_SIZE] = {0};
            for (int k = i; k < i + 3; k++) {
                for (int l = j; l < j + 3; l++) {
                    int value = board->board[k][l];
                    if (values[value - 1] == 1) {
                        return 0;
                    }
                    values[value - 1] = 1;
                }
            }
        }
    }

    // If all the checks pass, then the board is solved
    return 1;
}