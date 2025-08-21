//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void init_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Populating the grid with random live cells ('O') and dead cells ('.')
            grid[i][j] = (rand() % 2) ? 'O' : '.';
        }
    }
}

void display_grid(char grid[HEIGHT][WIDTH]) {
    system("clear"); // Clears the terminal for a cleaner view
    printf("\nWelcome to the Game of Life! Let's watch it thrive!\n\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int new_x = (x + i + HEIGHT) % HEIGHT; // Wrap around vertically
            int new_y = (y + j + WIDTH) % WIDTH; // Wrap around horizontally
            if (grid[new_x][new_y] == 'O') {
                count++;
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
            if (grid[i][j] == 'O') {
                // Alive cell with fewer than 2 neighbors dies (underpopulation)
                // Alive cell with 2 or 3 neighbors lives
                // Alive cell with more than 3 neighbors dies (overpopulation)
                if (neighbors < 2 || neighbors > 3) {
                    new_grid[i][j] = '.';
                } else {
                    new_grid[i][j] = 'O';
                }
            } else {
                // Dead cell with exactly 3 neighbors becomes alive
                if (neighbors == 3) {
                    new_grid[i][j] = 'O';
                } else {
                    new_grid[i][j] = '.';
                }
            }
        }
    }

    // Copy the new grid to the current grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    char grid[HEIGHT][WIDTH];
    int generations = 10; // You can modify this value!

    srand(time(0));
    init_grid(grid);

    for (int gen = 0; gen < generations; gen++) {
        display_grid(grid);
        update_grid(grid);
        usleep(500000); // Pause for half a second for a lively display
    }

    printf("Thank you for watching the Game of Life bloom! Bye!\n");
    return 0;
}