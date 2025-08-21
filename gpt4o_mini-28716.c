//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: futuristic
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define SUBGRID_SIZE 3

// Structure to represent a Sudoku puzzle
typedef struct {
    int grid[SIZE][SIZE];
} Sudoku;

// Function prototypes
void initializeSudoku(Sudoku *sudoku);
void printSudoku(const Sudoku *sudoku);
bool isValid(const Sudoku *sudoku, int row, int col, int num);
bool solveSudoku(Sudoku *sudoku);
bool findEmptyPosition(const Sudoku *sudoku, int *row, int *col);

// Main function
int main() {
    Sudoku sudoku;

    // Initialize the Sudoku puzzle with random values
    initializeSudoku(&sudoku);

    printf("Initial Sudoku Puzzle:\n");
    printSudoku(&sudoku);

    if (solveSudoku(&sudoku)) {
        printf("\nSolved Sudoku Puzzle:\n");
        printSudoku(&sudoku);
    } else {
        printf("No solution exists!\n");
    }

    return 0;
}

// Function to initialize the Sudoku grid with random values
void initializeSudoku(Sudoku *sudoku) {
    srand(time(NULL));
    
    // Fill the diagonal subgrids with random numbers
    for (int i = 0; i < SIZE; i += SUBGRID_SIZE) {
        for (int j = 0; j < SIZE; j += SUBGRID_SIZE) {
            for (int num = 1; num <= SIZE; num++) {
                int row = rand() % SUBGRID_SIZE + i;
                int col = rand() % SUBGRID_SIZE + j;
                if (isValid(sudoku, row, col, num)) {
                    sudoku->grid[row][col] = num;
                }
            }
        }
    }

    // Fill the remaining cells
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (sudoku->grid[row][col] == 0) {
                sudoku->grid[row][col] = rand() % (SIZE + 1);
            }
        }
    }
}

// Function to print the Sudoku puzzle
void printSudoku(const Sudoku *sudoku) {
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            printf("%d ", sudoku->grid[r][d]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if a number can be placed in a given position
bool isValid(const Sudoku *sudoku, int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (sudoku->grid[row][x] == num || sudoku->grid[x][col] == num) {
            return false;
        }
    }

    int startRow = row - row % SUBGRID_SIZE;
    int startCol = col - col % SUBGRID_SIZE;

    for (int r = 0; r < SUBGRID_SIZE; r++) {
        for (int d = 0; d < SUBGRID_SIZE; d++) {
            if (sudoku->grid[r + startRow][d + startCol] == num) {
                return false;
            }
        }
    }

    return true;
}

// Function to solve the Sudoku puzzle using backtracking
bool solveSudoku(Sudoku *sudoku) {
    int row, col;

    if (!findEmptyPosition(sudoku, &row, &col)) {
        return true; // Puzzle solved
    }

    for (int num = 1; num <= SIZE; num++) {
        if (isValid(sudoku, row, col, num)) {
            sudoku->grid[row][col] = num;

            if (solveSudoku(sudoku)) {
                return true;
            }

            // Resetting the cell on backtrack
            sudoku->grid[row][col] = 0;
        }
    }

    return false; // Trigger backtracking
}

// Function to find an empty position in the Sudoku grid
bool findEmptyPosition(const Sudoku *sudoku, int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (sudoku->grid[*row][*col] == 0) {
                return true; // Return the position of an empty spot
            }
        }
    }
    return false; // No empty spot found
}