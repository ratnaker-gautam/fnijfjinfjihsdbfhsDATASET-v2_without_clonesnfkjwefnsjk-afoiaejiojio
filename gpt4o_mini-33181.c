//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void initializeGrid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0; // Initialize to dead cells
        }
    }
}

void displayGrid(int grid[HEIGHT][WIDTH]) {
    system("clear");
    printf("Press 'q' to quit.\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1)
                printf("■ "); // Alive cell
            else
                printf("□ "); // Dead cell
        }
        printf("\n");
    }
    printf("\n");
}

int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = (x + i + HEIGHT) % HEIGHT; // Wrap around vertically
            int newY = (y + j + WIDTH) % WIDTH; // Wrap around horizontally
            count += grid[newX][newY];
        }
    }
    return count;
}

void updateGrid(int grid[HEIGHT][WIDTH]) {
    int newGrid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == 1) {
                newGrid[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0; // Survive or die
            } else {
                newGrid[i][j] = (neighbors == 3) ? 1 : 0; // Reproduce if exactly three neighbors
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

void setInitialState(int grid[HEIGHT][WIDTH]) {
    printf("Set the initial state of the grid:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("Cell (%d,%d): (0 for dead, 1 for alive) ", i, j);
            scanf("%d", &grid[i][j]);
        }
    }
}

int main() {
    int grid[HEIGHT][WIDTH];
    initializeGrid(grid);
    setInitialState(grid);

    char input;
    do {
        displayGrid(grid);
        updateGrid(grid);
        usleep(500000); // Sleep for half a second
        printf("Would you like to see the next generation? (y/n/q): ");
        scanf(" %c", &input);
        if (input == 'q') {
            break; // Quit the program
        }
    } while (input == 'y');

    printf("Thank you for playing!\n");
    return 0;
}