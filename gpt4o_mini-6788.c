//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20

void initialize(char grid[HEIGHT][WIDTH]);
void print_grid(char grid[HEIGHT][WIDTH]);
void update_grid(char grid[HEIGHT][WIDTH]);
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    initialize(grid);

    while (1) {
        print_grid(grid);
        update_grid(grid);
        usleep(500000); // Sleep for 500 milliseconds
        system("clear"); // Clear the terminal
    }

    return 0;
}

void initialize(char grid[HEIGHT][WIDTH]) {
    // Randomly populate the grid with live cells
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? '*' : ' ' ; // Randomly assign '*' or space
        }
    }
}

void print_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("\nPress Ctrl+C to exit.\n");
}

void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == '*' && (neighbors < 2 || neighbors > 3)) {
                new_grid[i][j] = ' '; // Cell dies
            } else if (grid[i][j] == ' ' && neighbors == 3) {
                new_grid[i][j] = '*'; // Cell becomes alive
            } else {
                new_grid[i][j] = grid[i][j]; // Cell remains the same
            }
        }
    }

    // Copy new grid to the current grid
    memcpy(grid, new_grid, sizeof(new_grid));
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nx = x + i;
            int ny = y + j;

            // Check bounds
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                count += (grid[nx][ny] == '*') ? 1 : 0;
            }
        }
    }

    return count;
}