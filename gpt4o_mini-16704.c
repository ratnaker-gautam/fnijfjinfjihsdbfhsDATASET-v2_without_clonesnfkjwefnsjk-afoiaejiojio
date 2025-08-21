//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

// Function declarations
void initialize_grid(char grid[HEIGHT][WIDTH]);
void display_grid(char grid[HEIGHT][WIDTH]);
void update_grid(char grid[HEIGHT][WIDTH]);
int count_alive_neighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    char choice;

    // Initialize grid
    initialize_grid(grid);

    // User input to set initial state
    printf("Welcome to Conway's Game of Life!\n");
    printf("Use 'O' to mark alive cells and '.' for dead cells.\n");
    printf("Enter your initial configuration (20 rows, 20 columns):\n");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            choice = getchar();
            grid[i][j] = (choice == ALIVE) ? ALIVE : DEAD;
        }
        getchar(); // Consume newline
    }

    // Main game loop
    while (1) {
        system("clear");
        display_grid(grid);
        update_grid(grid);
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}

void initialize_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = DEAD;
        }
    }
}

void display_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_alive_neighbors(grid, i, j);

            if (grid[i][j] == ALIVE) {
                // Rule 1 or 3: Any live cell with two or three live neighbors survives.
                new_grid[i][j] = (alive_neighbors == 2 || alive_neighbors == 3) ? ALIVE : DEAD;
            } else {
                // Rule 4: Any dead cell with exactly three live neighbors becomes a live cell.
                new_grid[i][j] = (alive_neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }

    // Update original grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int count_alive_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int alive_count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int new_x = x + i;
            int new_y = y + j;

            // Count only valid cells
            if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
                if (grid[new_x][new_y] == ALIVE) {
                    alive_count++;
                }
            }
        }
    }
    return alive_count;
}