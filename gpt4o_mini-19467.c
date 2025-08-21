//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void initialize(char grid[HEIGHT][WIDTH]);
void display(char grid[HEIGHT][WIDTH]);
void update(char grid[HEIGHT][WIDTH]);
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y);
void clear_screen();

int main() {
    char grid[HEIGHT][WIDTH];
    initialize(grid);
    
    printf("Welcome to the SHOCKING Game of Life! 😱\n");
    display(grid);
    
    while (1) {
        printf("\nUpdating grid...\n");
        sleep(1); // Pause for dramatic effect
        clear_screen();
        update(grid);
        display(grid);
    }

    return 0;
}

void initialize(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? '#' : ' '; // Randomly populates the grid with alive ('#') or dead (' ')
        }
    }
}

void display(char grid[HEIGHT][WIDTH]) {
    printf("Grid State:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("🌀 Are you ready for the next generation? 🌀\n");
}

void update(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == '#') {
                // Applies rules to determine the life or death of the cell
                new_grid[i][j] = (neighbors < 2 || neighbors > 3) ? ' ' : '#'; // Underpopulation or overpopulation
            } else {
                new_grid[i][j] = (neighbors == 3) ? '#' : ' '; // Reproduction
            }
        }
    }
    
    // Copy new_grid to grid for the next iteration
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                count += (grid[nx][ny] == '#') ? 1 : 0; // Count alive neighbors
            }
        }
    }
    return count;
}

void clear_screen() {
    // Clears the terminal screen for a dramatic effect
    printf("\033[H\033[J"); // ANSI escape codes to clear screen
}