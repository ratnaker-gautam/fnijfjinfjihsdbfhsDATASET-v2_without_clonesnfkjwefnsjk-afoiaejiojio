//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define N 9
#define NR 3
#define NC 3

// Sudoku puzzle
int grid[N][N];

// Function to print the puzzle
void print_puzzle() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the puzzle is solved
int is_solved() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to check if the value is safe to place in the cell
int is_safe(int row, int col, int value) {
    // Check row and column
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == value || grid[i][col] == value) {
            return 0;
        }
    }

    // Check 3x3 box
    int box_row = row / NR;
    int box_col = col / NC;
    for (int i = box_row * NR; i < box_row * NR + NR; i++) {
        for (int j = box_col * NC; j < box_col * NC + NC; j++) {
            if (grid[i][j] == value) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to solve the puzzle using backtracking
int solve_puzzle() {
    // If the puzzle is solved, return true
    if (is_solved()) {
        return 1;
    }

    // Find an empty cell
    int row = -1, col = -1;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 0) {
                row = i;
                col = j;
                break;
            }
        }
    }

    // If no empty cell was found, return false
    if (row == -1) {
        return 0;
    }

    // Try all possible values for the empty cell
    for (int value = 1; value <= N; value++) {
        // If the value is safe to place in the cell, place it and recursively solve the puzzle
        if (is_safe(row, col, value)) {
            grid[row][col] = value;
            if (solve_puzzle()) {
                return 1;
            }
            // If the puzzle could not be solved with the current value, reset the cell to 0
            grid[row][col] = 0;
        }
    }

    // If no possible values for the empty cell could solve the puzzle, return false
    return 0;
}

int main() {
    // Initialize the puzzle
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }

    // Read the puzzle from a file
    FILE *fp = fopen("puzzle.txt", "r");
    if (fp == NULL) {
        printf("Error opening puzzle file.\n");
        return 1;
    }
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            fscanf(fp, "%d ", &grid[i][j]);
        }
    }
    fclose(fp);

    // Print the puzzle
    printf("Initial puzzle:\n");
    print_puzzle();

    // Solve the puzzle
    if (solve_puzzle()) {
        printf("Solved puzzle:\n");
        print_puzzle();
    } else {
        printf("Puzzle could not be solved.\n");
    }

    return 0;
}