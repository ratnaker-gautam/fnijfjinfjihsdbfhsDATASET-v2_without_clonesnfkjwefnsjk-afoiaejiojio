//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20

void initialize_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0; // All cells start dead
        }
    }
}

void display_grid(int grid[HEIGHT][WIDTH]) {
    system("clear"); // clear console for Linux
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("■ "); // living cell
            } else {
                printf("□ "); // dead cell
            }
        }
        printf("\n");
    }
}

int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                count += grid[nx][ny];
            }
        }
    }
    return count;
}

void update_grid(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == 1) {
                new_grid[i][j] = (alive_neighbors == 2 || alive_neighbors == 3) ? 1 : 0;
            } else {
                new_grid[i][j] = (alive_neighbors == 3) ? 1 : 0;
            }
        }
    }
    
    memcpy(grid, new_grid, sizeof(new_grid));
}

void toggle_cell(int grid[HEIGHT][WIDTH], int x, int y) {
    if (grid[x][y] == 1) {
        grid[x][y] = 0; // Make dead
    } else {
        grid[x][y] = 1; // Make alive
    }
}

void take_input(int grid[HEIGHT][WIDTH]) {
    int running = 1;
    while (running) {
        display_grid(grid);
        printf("Enter coordinates to toggle (x y) or '-1 -1' to run: ");
        int x, y;
        scanf("%d %d", &x, &y);
        if (x == -1 && y == -1) {
            running = 0; // Start the game
        } else {
            toggle_cell(grid, x, y);
        }
    }
}

int main() {
    int grid[HEIGHT][WIDTH];
    initialize_grid(grid);

    printf("Welcome to Conway's Game of Life!\n");
    printf("Toggle cells by entering their coordinates (x y).\n");
    printf("Enter '-1 -1' to start automaton!\n");

    take_input(grid);

    while (1) {
        display_grid(grid);
        update_grid(grid);
        usleep(500000); // Slow down the simulation
    }

    return 0;
}