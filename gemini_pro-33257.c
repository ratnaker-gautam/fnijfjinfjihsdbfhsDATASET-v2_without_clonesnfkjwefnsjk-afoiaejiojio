//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: thoughtful
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
    int possibilities;
} Cell;

typedef struct {
    Cell cells[9][9];
} Board;

static Board board;

// Check if the board is solved
static bool is_solved() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board.cells[i][j].value == 0) {
                return false;
            }
        }
    }
    return true;
}

// Check if the given value is valid for the given cell
static bool is_valid(int i, int j, int value) {
    // Check if the value is already in the row
    for (int k = 0; k < 9; k++) {
        if (board.cells[i][k].value == value) {
            return false;
        }
    }

    // Check if the value is already in the column
    for (int k = 0; k < 9; k++) {
        if (board.cells[k][j].value == value) {
            return false;
        }
    }

    // Check if the value is already in the 3x3 box
    int box_i = i / 3;
    int box_j = j / 3;
    for (int k = box_i * 3; k < box_i * 3 + 3; k++) {
        for (int l = box_j * 3; l < box_j * 3 + 3; l++) {
            if (board.cells[k][l].value == value) {
                return false;
            }
        }
    }

    return true;
}

// Solve the board using backtracking
static void solve() {
    // Find the first empty cell
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (board.cells[i][j].value == 0) {
                goto found;
            }
        }
    }
    return;

found:
    // Try all possible values for the empty cell
    for (int value = 1; value <= 9; value++) {
        if (is_valid(i, j, value)) {
            // Set the value and recurse
            board.cells[i][j].value = value;
            solve();
            // If the board is solved, return
            if (is_solved()) {
                return;
            }
            // Otherwise, reset the value and continue
            board.cells[i][j].value = 0;
        }
    }
}

// Print the board
static void print_board() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", board.cells[i][j].value);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the board
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board.cells[i][j].value = 0;
            board.cells[i][j].possibilities = 0b111111111;
        }
    }

    // Read the board from the user
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            scanf("%d", &board.cells[i][j].value);
        }
    }

    // Solve the board
    solve();

    // Print the solved board
    print_board();

    return 0;
}