//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define SIZE 9

typedef struct {
    int x, y;
} Point;

int grid[SIZE][SIZE];
int solved[SIZE][SIZE];

int main() {
    // Read the input grid from the user.
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            scanf("%d", &grid[i][j]);
        }
    }

    // Solve the Sudoku puzzle.
    solve();

    // Print the solved grid.
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", solved[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void solve() {
    // Find an empty cell.
    Point empty;
    if (!findEmptyCell(&empty)) {
        // The grid is already solved.
        return;
    }

    // Try all possible values for the empty cell.
    for (int value = 1; value <= SIZE; value++) {
        // Check if the value is valid.
        if (isValid(empty.x, empty.y, value)) {
            // Set the value of the empty cell.
            grid[empty.x][empty.y] = value;

            // Solve the rest of the grid.
            solve();

            // If the rest of the grid was solved, then this value is valid.
            if (isSolved()) {
                return;
            }

            // Otherwise, reset the value of the empty cell.
            grid[empty.x][empty.y] = 0;
        }
    }
}

int findEmptyCell(Point *empty) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                empty->x = i;
                empty->y = j;
                return 1;
            }
        }
    }

    return 0;
}

int isValid(int x, int y, int value) {
    // Check if the value is already present in the row.
    for (int i = 0; i < SIZE; i++) {
        if (grid[x][i] == value) {
            return 0;
        }
    }

    // Check if the value is already present in the column.
    for (int j = 0; j < SIZE; j++) {
        if (grid[j][y] == value) {
            return 0;
        }
    }

    // Check if the value is already present in the 3x3 box.
    int boxX = x / 3;
    int boxY = y / 3;
    for (int i = boxX * 3; i < boxX * 3 + 3; i++) {
        for (int j = boxY * 3; j < boxY * 3 + 3; j++) {
            if (grid[i][j] == value) {
                return 0;
            }
        }
    }

    return 1;
}

int isSolved() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                return 0;
            }
        }
    }

    return 1;
}