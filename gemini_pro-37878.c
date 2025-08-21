//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9
#define NR 3
#define NC 3

// Cell structure
typedef struct {
    int val;
    int cand[N];
    int n_cand;
} Cell;

// Board structure
typedef struct {
    Cell cells[N][N];
} Board;

// Function to print the board
void print_board(Board* board) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", board->cells[i][j].val);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if the board is valid
int is_valid(Board* board) {
    // Check each row
    for (int i = 0; i < N; i++) {
        int row[N] = {0};
        for (int j = 0; j < N; j++) {
            if (board->cells[i][j].val != 0 && row[board->cells[i][j].val - 1] == 1) {
                return 0;
            }
            row[board->cells[i][j].val - 1] = 1;
        }
    }

    // Check each column
    for (int j = 0; j < N; j++) {
        int col[N] = {0};
        for (int i = 0; i < N; i++) {
            if (board->cells[i][j].val != 0 && col[board->cells[i][j].val - 1] == 1) {
                return 0;
            }
            col[board->cells[i][j].val - 1] = 1;
        }
    }

    // Check each box
    for (int r = 0; r < NR; r++) {
        for (int c = 0; c < NC; c++) {
            int box[N] = {0};
            for (int i = r * NR; i < (r + 1) * NR; i++) {
                for (int j = c * NC; j < (c + 1) * NC; j++) {
                    if (board->cells[i][j].val != 0 && box[board->cells[i][j].val - 1] == 1) {
                        return 0;
                    }
                    box[board->cells[i][j].val - 1] = 1;
                }
            }
        }
    }

    return 1;
}

// Function to find the next empty cell
int find_empty_cell(Board* board, int* row, int* col) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board->cells[i][j].val == 0) {
                *row = i;
                *col = j;
                return 1;
            }
        }
    }
    return 0;
}

// Function to solve the board using backtracking
int solve_sudoku(Board* board) {
    int row, col;
    if (!find_empty_cell(board, &row, &col)) {
        return is_valid(board);
    }

    for (int i = 0; i < N; i++) {
        // Check if the value is valid
        if (is_valid(board)) {
            board->cells[row][col].val = i + 1;
            if (solve_sudoku(board)) {
                return 1;
            }
            board->cells[row][col].val = 0;
        }
    }

    return 0;
}

// Main function
int main() {
    // Create a board
    Board board;

    // Initialize the board
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board.cells[i][j].val = 0;
            for (int k = 0; k < N; k++) {
                board.cells[i][j].cand[k] = 0;
            }
            board.cells[i][j].n_cand = 0;
        }
    }

    // Solve the board
    if (solve_sudoku(&board)) {
        print_board(&board);
    } else {
        printf("No solution found.\n");
    }

    return 0;
}