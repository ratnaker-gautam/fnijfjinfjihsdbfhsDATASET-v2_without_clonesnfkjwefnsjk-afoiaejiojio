//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void initializeGrid(int grid[WIDTH][HEIGHT]);
void printGrid(int grid[WIDTH][HEIGHT]);
void updateGrid(int grid[WIDTH][HEIGHT]);
int countNeighbors(int grid[WIDTH][HEIGHT], int x, int y);

int main() {
    int grid[WIDTH][HEIGHT];
    
    initializeGrid(grid);

    char command;
    while(1) {
        printf("\033[H\033[J"); // Clear screen
        printGrid(grid);

        printf("Press 'n' for next generation, 'q' to quit: ");
        command = getchar();
        getchar(); // Consume the newline character

        if(command == 'n') {
            updateGrid(grid);
        } else if(command == 'q') {
            break;
        }
    }
    
    return 0;
}

void initializeGrid(int grid[WIDTH][HEIGHT]) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y] = rand() % 2; // Randomly fill grid
        }
    }
}

void printGrid(int grid[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[x][y] == 1) {
                printf("O"); // Live cell
            } else {
                printf("."); // Dead cell
            }
        }
        printf("\n");
    }
}

void updateGrid(int grid[WIDTH][HEIGHT]) {
    int newGrid[WIDTH][HEIGHT];

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            int liveNeighbors = countNeighbors(grid, x, y);

            if (grid[x][y] == 1) {
                // Rule 1 or Rule 3
                newGrid[x][y] = (liveNeighbors == 2 || liveNeighbors == 3) ? 1 : 0;
            } else {
                // Rule 4
                newGrid[x][y] = (liveNeighbors == 3) ? 1 : 0;
            }
        }
    }

    // Copy newGrid back to grid
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y] = newGrid[x][y];
        }
    }
}

int countNeighbors(int grid[WIDTH][HEIGHT], int x, int y) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // skip the cell itself
            
            int newX = x + i;
            int newY = y + j;

            // Count valid neighbors
            if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
                count += grid[newX][newY];
            }
        }
    }
    
    return count;
}