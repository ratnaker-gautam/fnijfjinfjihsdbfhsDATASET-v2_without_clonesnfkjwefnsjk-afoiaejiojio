//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: medieval
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9
#define UNASSIGNED 0

// A magical grid, where every number must abide by the sacred rules
int grid[SIZE][SIZE] = {
    {5, 3, UNASSIGNED, UNASSIGNED, 7, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED},
    {6, UNASSIGNED, UNASSIGNED, 1, 9, 5, UNASSIGNED, UNASSIGNED, UNASSIGNED},
    {UNASSIGNED, 9, 8, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6, UNASSIGNED},
    {8, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6, UNASSIGNED, UNASSIGNED, UNASSIGNED, 3},
    {4, UNASSIGNED, UNASSIGNED, 8, UNASSIGNED, 3, UNASSIGNED, UNASSIGNED, 1},
    {7, UNASSIGNED, UNASSIGNED, UNASSIGNED, 2, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6},
    {UNASSIGNED, 6, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 2, 8, UNASSIGNED},
    {UNASSIGNED, UNASSIGNED, UNASSIGNED, 4, 1, 9, UNASSIGNED, UNASSIGNED, 5},
    {UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 8, UNASSIGNED, UNASSIGNED, 7, 9}
};

// A scribe's quill to unearth the unassigned cells
bool findUnassignedLocation(int* row, int* col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == UNASSIGNED) {
                return true; // The quest to fill continues
            }
        }
    }
    return false; // No more unassigned realms
}

// A crusader to verify the truth of numbers before placing on sacred grounds
bool usedInRow(int row, int num) {
    for (int col = 0; col < SIZE; col++) {
        if (grid[row][col] == num) {
            return true; // A treacherous number found
        }
    }
    return false; // The row is pure
}

bool usedInCol(int col, int num) {
    for (int row = 0; row < SIZE; row++) {
        if (grid[row][col] == num) {
            return true; // Another wicked number found
        }
    }
    return false; // The column is safe
}

bool usedInBox(int startRow, int startCol, int num) {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (grid[row + startRow][col + startCol] == num) {
                return true; // A mischievous number lurking in the box
            }
        }
    }
    return false; // The box is clear
}

// A wise sage to determine if placing a number here is wise
bool isSafe(int row, int col, int num) {
    return !usedInRow(row, num) &&
           !usedInCol(col, num) &&
           !usedInBox(row - row % 3, col - col % 3, num);
}

// The noble spell that conjures solutions to the riddles of Sudoku
bool solveSudoku() {
    int row, col; // Seek the location
    if (!findUnassignedLocation(&row, &col)) return true; // Enchanted completion

    for (int num = 1; num <= 9; num++) { // The digits which we may summon
        if (isSafe(row, col, num)) { // If the realm allows
            grid[row][col] = num; // Place the number upon the grid

            if (solveSudoku()) return true; // Huzzah! A solution derived

            grid[row][col] = UNASSIGNED; // The number shall be banished if not fitting
        }
    }
    return false; // No solution possible; retreat!
}

// A bard's recounting of the completed puzzle
void printGrid() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

// The festivity to initiate the quest of Sudoku solving
int main() {
    printf("Behold the Sudoku Challenge:\n");
    printGrid();

    if (solveSudoku()) {
        printf("The noble solution hath been found:\n");
        printGrid();
    } else {
        printf("Alas, no solution can be conjured...\n");
    }
    
    return 0; // The quest concludes, and we return to the realm of the living
}