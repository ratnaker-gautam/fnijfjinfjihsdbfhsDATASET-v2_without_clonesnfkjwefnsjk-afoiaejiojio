//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20

void initialize(int grid[HEIGHT][WIDTH]);
void print_grid(int grid[HEIGHT][WIDTH]);
void update_grid(int grid[HEIGHT][WIDTH], int new_grid[HEIGHT][WIDTH]);
int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y);
void clear_screen();

int main() {
    int grid[HEIGHT][WIDTH];
    int new_grid[HEIGHT][WIDTH];

    initialize(grid);
    print_grid(grid);
    
    while (1) {
        update_grid(grid, new_grid);
        clear_screen();
        print_grid(new_grid);
        
        // Copy new grid back to original grid
        for (int y = 0; y < HEIGHT; y++)
            for (int x = 0; x < WIDTH; x++)
                grid[y][x] = new_grid[y][x];

        usleep(200000); // 200 milliseconds delay
    }

    return 0;
}

void initialize(int grid[HEIGHT][WIDTH]) {
    // Initialize with a predefined pattern (Glider)
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            grid[y][x] = 0;

    // Setting up the Glider pattern
    grid[1][2] = 1;
    grid[2][3] = 1;
    grid[3][1] = 1;
    grid[3][2] = 1;
    grid[3][3] = 1;
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == 1) {
                printf("█");  // Live cell
            } else {
                printf(" ");  // Dead cell
            }
        }
        printf("\n");
    }
}

void update_grid(int grid[HEIGHT][WIDTH], int new_grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int live_neighbors = count_neighbors(grid, x, y);
            // Apply the rules of the Game of Life:
            if (grid[y][x] == 1) {
                new_grid[y][x] = (live_neighbors == 2 || live_neighbors == 3) ? 1 : 0;
            } else {
                new_grid[y][x] = (live_neighbors == 3) ? 1 : 0;
            }
        }
    }
}

int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int j = -1; j <= 1; j++) {
        for (int i = -1; i <= 1; i++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += grid[ny][nx];
            }
        }
    }
    return count;
}

void clear_screen() {
    // ANSI escape code to clear the terminal screen
    printf("\033[H\033[J");
}