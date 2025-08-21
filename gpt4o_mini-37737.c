//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdbool.h>

// A fateful tale of love and conflict: The Sudoku Puzzle
#define N 9

// A tragic character, our grid that holds promises unfulfilled
int grid[N][N] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
};

// To know if a number is but a shadow upon this world
bool isSafe(int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num || grid[x][col] == num || 
            grid[row - row % 3 + x / 3][col - col % 3 + x % 3] == num) {
            return false;
        }
    }
    return true;
}

// Love's grand design: the act of solving the puzzle
bool solveSudoku() {
    int row, col;
    bool isEmpty = true;

    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                isEmpty = false;
                break;
            }
        }
        if (!isEmpty) {
            break;
        }
    }

    if (isEmpty) {
        return true; // The puzzle is complete, with love fulfilled
    }

    for (int num = 1; num <= N; num++) {
        if (isSafe(row, col, num)) {
            grid[row][col] = num; // The heart accepts the new lover

            // Recursively pursue this path of love
            if (solveSudoku()) {
                return true; // The path leads to sweet success
            }

            // The heart must retreat, alas
            grid[row][col] = 0;
        }
    }
    return false; // No love found, our tale is not complete
}

// Let us unveil the story upon the page
void printGrid() {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

// Now we summon the spirits of programming
int main() {
    printf("A tale of love and numbers...\n");
    if (solveSudoku()) {
        printf("The puzzle solved,\n");
        printGrid();
    } else {
        printf("Alas! The puzzle remains unsolved, a heart left broken...\n");
    }
    return 0;
}