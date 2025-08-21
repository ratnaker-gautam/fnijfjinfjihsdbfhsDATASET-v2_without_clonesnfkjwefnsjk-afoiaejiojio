//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 50
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

void initialize(char grid[HEIGHT][WIDTH]);
void display(char grid[HEIGHT][WIDTH]);
void update(char grid[HEIGHT][WIDTH]);
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    
    initialize(grid);
    
    while(1) {
        display(grid);
        update(grid);
        usleep(200000); // Sleep for 200 milliseconds
    }
    
    return 0;
}

void initialize(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 10 < 3) // 30% chance to be alive
                grid[i][j] = ALIVE;
            else
                grid[i][j] = DEAD;
        }
    }
}

void display(char grid[HEIGHT][WIDTH]) {
    system("clear");  // Clear the terminal screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void update(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_neighbors(grid, i, j);

            if (grid[i][j] == ALIVE) {
                // Any live cell with fewer than two live neighbors dies (underpopulation)
                // Any live cell with two or three live neighbors lives on
                // Any live cell with more than three live neighbors dies (overpopulation)
                if (alive_neighbors < 2 || alive_neighbors > 3)
                    new_grid[i][j] = DEAD;
                else
                    new_grid[i][j] = ALIVE;
            } else {
                // Any dead cell with exactly three live neighbors becomes a live cell (reproduction)
                if (alive_neighbors == 3)
                    new_grid[i][j] = ALIVE;
                else
                    new_grid[i][j] = DEAD;
            }
        }
    }

    // Copy new grid to the original grid
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = new_grid[i][j];
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int nx = (x + dx + HEIGHT) % HEIGHT; // Wrap around vertically
            int ny = (y + dy + WIDTH) % WIDTH;   // Wrap around horizontally
            if (grid[nx][ny] == ALIVE) count++;
        }
    }
    return count;
}