//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define SIZE 20 // Size of the grid

void initializeGrid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            grid[i][j] = 0;
}

void printGrid(int grid[SIZE][SIZE]) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1)
                printf(" O ");
            else
                printf(" . ");
        }
        printf("\n");
    }
}

int countNeighbors(int grid[SIZE][SIZE], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = x + i;
            int newY = y + j;
            if (newX >= 0 && newX < SIZE && newY >= 0 && newY < SIZE) {
                count += grid[newX][newY];
            }
        }
    }
    return count;
}

void updateGrid(int grid[SIZE][SIZE]) {
    int newGrid[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            newGrid[i][j] = grid[i][j];

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == 1) { // Live cell
                if (neighbors < 2 || neighbors > 3)
                    newGrid[i][j] = 0; // Die
            } else { // Dead cell
                if (neighbors == 3)
                    newGrid[i][j] = 1; // Come to life
            }
        }
    }

    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            grid[i][j] = newGrid[i][j];
}

int main() {
    int grid[SIZE][SIZE];
    initializeGrid(grid);

    printf("Welcome to the Game of Life!\n");
    printf("Enter live cells coordinates (x y), enter -1 -1 to stop:\n");

    while (1) {
        int x, y;
        scanf("%d %d", &x, &y);
        if (x == -1 && y == -1) break;
        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
            grid[x][y] = 1; // Set live cell
        } else {
            printf("Invalid coordinates. Try again.\n");
        }
    }

    printf("Initial configuration:\n");
    printGrid(grid);
    sleep(2);

    while (1) {
        updateGrid(grid);
        printGrid(grid);
        sleep(1); // Pause for a second for better observation
    }

    return 0;
}