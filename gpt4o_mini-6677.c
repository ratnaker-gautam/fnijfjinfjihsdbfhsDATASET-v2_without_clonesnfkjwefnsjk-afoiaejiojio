//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20

void initialize(char grid[HEIGHT][WIDTH]);
void display(char grid[HEIGHT][WIDTH]);
void update(char grid[HEIGHT][WIDTH], char newGrid[HEIGHT][WIDTH]);
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    char newGrid[HEIGHT][WIDTH];
    
    initialize(grid);
    
    while (1) {
        display(grid);
        update(grid, newGrid);
        memcpy(grid, newGrid, sizeof(grid));
        usleep(200000); // Sleep for 200 milliseconds
        printf("\033[H\033[J"); // Clear console
    }
    
    return 0;
}

void initialize(char grid[HEIGHT][WIDTH]) {
    srand(time(NULL)); // Seed the random number generator
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Randomly set cells to alive or dead
            grid[y][x] = (rand() % 5 == 0) ? '*' : '.'; // 1 in 5 cells is alive
        }
    }
}

void display(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
    printf("\nPress Ctrl+C to exit.\n");
}

void update(char grid[HEIGHT][WIDTH], char newGrid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int aliveNeighbors = countNeighbors(grid, x, y);
            if (grid[y][x] == '*') {
                // Any live cell with fewer than two live neighbors dies
                // Any live cell with two or three live neighbors lives
                // Any live cell with more than three live neighbors dies
                newGrid[y][x] = (aliveNeighbors < 2 || aliveNeighbors > 3) ? '.' : '*';
            } else {
                // Any dead cell with exactly three live neighbors becomes a live cell
                newGrid[y][x] = (aliveNeighbors == 3) ? '*' : '.';
            }
        }
    }
}

int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue; // Ignore itself
            int nx = x + dx;
            int ny = y + dy;
            // Make sure we stay within bounds
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                if (grid[ny][nx] == '*') {
                    count++;
                }
            }
        }
    }
    return count;
}