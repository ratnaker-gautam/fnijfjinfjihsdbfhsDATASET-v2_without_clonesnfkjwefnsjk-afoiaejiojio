//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define N 9
#define NR 3
#define NC 3

// 2D array to store the puzzle
int puzzle[N][N];

// Function to print the solution
void printSolution()
{
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", puzzle[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the solution is valid
int isValidSolution()
{
    // Check rows
    for (int i = 0; i < N; i++) {
        int count[N] = {0};
        for (int j = 0; j < N; j++) {
            if (puzzle[i][j] > 0) {
                count[puzzle[i][j] - 1]++;
            }
        }
        for (int k = 0; k < N; k++) {
            if (count[k] > 1) {
                return 0;
            }
        }
    }

    // Check columns
    for (int j = 0; j < N; j++) {
        int count[N] = {0};
        for (int i = 0; i < N; i++) {
            if (puzzle[i][j] > 0) {
                count[puzzle[i][j] - 1]++;
            }
        }
        for (int k = 0; k < N; k++) {
            if (count[k] > 1) {
                return 0;
            }
        }
    }

    // Check boxes
    for (int x = 0; x < NR; x++) {
        for (int y = 0; y < NC; y++) {
            int count[N] = {0};
            for (int i = x * NR; i < x * NR + NR; i++) {
                for (int j = y * NC; j < y * NC + NC; j++) {
                    if (puzzle[i][j] > 0) {
                        count[puzzle[i][j] - 1]++;
                    }
                }
            }
            for (int k = 0; k < N; k++) {
                if (count[k] > 1) {
                    return 0;
                }
            }
        }
    }

    return 1;
}

// Function to find the next empty cell
int findEmptyCell(int *row, int *col)
{
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (puzzle[i][j] == 0) {
                *row = i;
                *col = j;
                return 1;
            }
        }
    }

    return 0;
}

// Function to solve the puzzle
int solveSudoku()
{
    int row, col;

    // Find an empty cell
    if (!findEmptyCell(&row, &col)) {
        return isValidSolution();
    }

    // Try all possible values for the empty cell
    for (int num = 1; num <= N; num++) {
        // Check if the value is valid
        if (isValidMove(row, col, num)) {
            puzzle[row][col] = num;

            // Recursively solve the puzzle
            if (solveSudoku()) {
                return 1;
            }

            // If the solution is not valid, reset the cell to 0
            puzzle[row][col] = 0;
        }
    }

    return 0;
}

// Function to check if a move is valid
int isValidMove(int row, int col, int num)
{
    // Check row
    for (int j = 0; j < N; j++) {
        if (puzzle[row][j] == num) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < N; i++) {
        if (puzzle[i][col] == num) {
            return 0;
        }
    }

    // Check box
    int x = (row / NR) * NR;
    int y = (col / NC) * NC;
    for (int i = x; i < x + NR; i++) {
        for (int j = y; j < y + NC; j++) {
            if (puzzle[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

// Main function
int main()
{
    // Initialize the puzzle
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            puzzle[i][j] = 0;
        }
    }

    // Read the puzzle from the user
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            scanf("%d", &puzzle[i][j]);
        }
    }

    // Solve the puzzle
    if (solveSudoku()) {
        // Print the solution
        printSolution();
    } else {
        // No solution found
        printf("No solution found\n");
    }

    return 0;
}