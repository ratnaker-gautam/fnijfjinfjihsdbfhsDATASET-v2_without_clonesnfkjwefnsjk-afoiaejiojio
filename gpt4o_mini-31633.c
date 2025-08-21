//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define ROWS 10
#define COLS 10

typedef struct {
    int value;
    char visual;
} Cell;

typedef struct {
    Cell cells[ROWS][COLS];
} Grid;

void initializeGrid(Grid *grid) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid->cells[i][j].value = rand() % 10; // Random values between 0-9
            grid->cells[i][j].visual = '.';
            if (grid->cells[i][j].value == 0)
                grid->cells[i][j].visual = '.';
            else if (grid->cells[i][j].value < 5)
                grid->cells[i][j].visual = '*';
            else
                grid->cells[i][j].visual = '#';
        }
    }
}

void displayGrid(const Grid *grid) {
    printf("\nGrid Visualization:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", grid->cells[i][j].visual);
        }
        printf("\n");
    }
}

void updateCell(Grid *grid, int row, int col, int value) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        grid->cells[row][col].value = value;
        // Update visual based on new value
        if (value == 0)
            grid->cells[row][col].visual = '.';
        else if (value < 5)
            grid->cells[row][col].visual = '*';
        else
            grid->cells[row][col].visual = '#';
    } else {
        printf("Invalid cell coordinates.\n");
    }
}

int main() {
    Grid grid;
    initializeGrid(&grid);
    displayGrid(&grid);

    // Example updates to the grid
    updateCell(&grid, 2, 3, 7);
    updateCell(&grid, 5, 5, 0);
    
    // Display updated grid
    displayGrid(&grid);

    return 0;
}