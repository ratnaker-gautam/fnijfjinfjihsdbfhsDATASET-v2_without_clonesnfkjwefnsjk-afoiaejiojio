//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20

void initialize(char grid[HEIGHT][WIDTH]);
void printGrid(char grid[HEIGHT][WIDTH]);
void updateGrid(char grid[HEIGHT][WIDTH], char newGrid[HEIGHT][WIDTH]);
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    char newGrid[HEIGHT][WIDTH];
    char choice;
    int running = 1;

    initialize(grid);

    while (running) {
        printGrid(grid);
        printf("Controls: (p)ause, (r)eset, (q)uit: ");
        choice = getchar();
        getchar(); // consume newline
        
        switch (choice) {
            case 'p':
                printf("Simulation paused. Press enter to resume...\n");
                getchar(); // wait for enter
                break;
            case 'r':
                initialize(grid);
                break;
            case 'q':
                running = 0;
                break;
            default:
                printf("Invalid option. Try again.\n");
                continue;
        }

        // Update the grid based on current state
        updateGrid(grid, newGrid);
        memcpy(grid, newGrid, sizeof(grid));

        // Slow down the simulation
        usleep(100000); // 100 ms
        printf("\033[H\033[J"); // Clear screen
    }

    return 0;
}

void initialize(char grid[HEIGHT][WIDTH]) {
    // Clear the grid
    memset(grid, ' ', sizeof(char) * HEIGHT * WIDTH);

    // Randomly fill initial live cells
    for (int i = 1; i < HEIGHT - 1; ++i) {
        for (int j = 1; j < WIDTH - 1; ++j) {
            grid[i][j] = rand() % 2 == 0 ? '*' : ' ';
        }
    }
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

void updateGrid(char grid[HEIGHT][WIDTH], char newGrid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == '*' && (neighbors < 2 || neighbors > 3)) {
                newGrid[i][j] = ' '; // Cell dies
            } else if (grid[i][j] == ' ' && neighbors == 3) {
                newGrid[i][j] = '*'; // Cell is born
            } else {
                newGrid[i][j] = grid[i][j]; // Remains the same
            }
        }
    }
}

int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Don't count self
            if (x + i >= 0 && x + i < HEIGHT && y + j >= 0 && y + j < WIDTH) {
                count += (grid[x + i][y + j] == '*') ? 1 : 0;
            }
        }
    }
    return count;
}