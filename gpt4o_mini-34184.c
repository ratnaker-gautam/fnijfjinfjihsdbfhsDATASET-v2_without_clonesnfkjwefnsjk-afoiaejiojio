//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10
#define ALIVE 'O'
#define DEAD ' '

void initialize_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = DEAD;
        }
    }
}

void randomize_grid(char grid[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2 == 0) ? ALIVE : DEAD;
        }
    }
}

void print_grid(char grid[HEIGHT][WIDTH]) {
    printf("\033[H\033[J");  // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the center cell
            int new_x = x + i;
            int new_y = y + j;
            if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
                if (grid[new_x][new_y] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    new_grid[i][j] = DEAD; // Underpopulation or overpopulation
                } else {
                    new_grid[i][j] = ALIVE; // Lives on to the next generation
                }
            } else {
                if (neighbors == 3) {
                    new_grid[i][j] = ALIVE; // Reproduction
                } else {
                    new_grid[i][j] = DEAD; // Remains dead
                }
            }
        }
    }
    memcpy(grid, new_grid, sizeof(new_grid)); // Update grid
}

int main() {
    char grid[HEIGHT][WIDTH];
    initialize_grid(grid);
    randomize_grid(grid);
    
    while (1) {
        print_grid(grid);
        update_grid(grid);
        usleep(200000);  // Sleep for 200 milliseconds
    }

    return 0;
}