//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20

void initializeGrid(int grid[HEIGHT][WIDTH]);
void printGrid(int grid[HEIGHT][WIDTH]);
void updateGrid(int grid[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]);
int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y);
void clearTerminal();

int main() {
    int grid[HEIGHT][WIDTH];
    int next[HEIGHT][WIDTH];
    char command;

    initializeGrid(grid);

    while (1) {
        clearTerminal();
        printGrid(grid);
        
        updateGrid(grid, next);

        // Copy next generation to grid
        memcpy(grid, next, sizeof(grid));

        // Sleep for a while
        usleep(200000); // Sleep for 200 milliseconds

        // User input to exit or continue
        printf("\nPress 'q' to exit or any key to continue: ");
        command = getchar();
        getchar(); // consume newline
        if (command == 'q') {
            break;
        }
    }

    return 0;
}

void initializeGrid(int grid[HEIGHT][WIDTH]) {
    // Initialize the grid with dead cells
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }

    // Add some gliders and other patterns
    grid[1][2] = 1;
    grid[2][3] = 1;
    grid[3][1] = 1;
    grid[3][2] = 1;
    grid[3][3] = 1;

    grid[5][8] = 1;
    grid[5][9] = 1;
    grid[6][8] = 1;

    grid[15][3] = 1;
    grid[15][4] = 1;
    grid[16][3] = 1;
    grid[16][4] = 1;
    grid[17][5] = 1;
    grid[17][6] = 1;
}

void printGrid(int grid[HEIGHT][WIDTH]) {
    // Print the grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("\033[1;32m■ \033[0m"); // Green color for alive cell
            } else {
                printf("\033[1;37m· "); // White color for dead cell
            }
        }
        printf("\n");
    }
}

void updateGrid(int grid[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]) {
    // Update the rule for the next generation based on the current generation
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == 1) {
                next[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                next[i][j] = (neighbors == 3) ? 1 : 0;
            }
        }
    }
}

int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    // Count the number of alive neighbors around a cell
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nx = (x + i + HEIGHT) % HEIGHT; // Wrap around vertically
            int ny = (y + j + WIDTH) % WIDTH;   // Wrap around horizontally
            count += grid[nx][ny];
        }
    }
    return count;
}

void clearTerminal() {
    // Clear the terminal for better output
    printf("\033[H\033[J");
}