//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD ' '

// Function prototypes
void initialize_grid(char grid[HEIGHT][WIDTH]);
void display_grid(char grid[HEIGHT][WIDTH]);
void update_grid(char grid[HEIGHT][WIDTH]);
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    char command;

    initialize_grid(grid);

    printf("Welcome to Conway's Game of Life!\n");
    printf("Press 's' to set an initial state or 'q' to quit:\n");

    while (1) {
        command = getchar();
        getchar(); // To consume newline

        if (command == 'q') {
            printf("Exiting the game.\n");
            break;
        } else if (command == 's') {
            printf("Enter the initial state (20x20 grid, use 'O' for alive, space for dead):\n");
            for (int i = 0; i < HEIGHT; i++) {
                for (int j = 0; j < WIDTH; j++) {
                    char c = getchar();
                    grid[i][j] = (c == ALIVE || c == DEAD) ? c : DEAD;
                }
                getchar(); // To consume newline
            }
            printf("Initial state set!\n");
        } else {
            printf("Invalid command. Use 's' to set the initial state or 'q' to quit.\n");
        }

        // Game loop
        while (1) {
            display_grid(grid);
            update_grid(grid);
            usleep(200000); // Pause for visibility (200ms)
            printf("Press 'q' to quit or any other key to continue...\n");
            command = getchar();
            getchar(); // To consume newline
            if (command == 'q') break;
        }
    }

    return 0;
}

void initialize_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = DEAD; // Set all cells to dead
        }
    }
}

void display_grid(char grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the console for visibility
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("Press 's' to set a new state or any key to continue...\n");
}

void update_grid(char grid[HEIGHT][WIDTH]) {
    char temp[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == ALIVE) {
                // Any live cell with fewer than two live neighbors dies
                // Any live cell with two or three live neighbors lives
                // Any live cell with more than three live neighbors dies
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    temp[i][j] = DEAD;
                } else {
                    temp[i][j] = ALIVE;
                }
            } else {
                // Any dead cell with exactly three live neighbors becomes a live cell
                if (alive_neighbors == 3) {
                    temp[i][j] = ALIVE;
                } else {
                    temp[i][j] = DEAD;
                }
            }
        }
    }

    // Copy temp grid back to original grid
    memcpy(grid, temp, sizeof(temp));
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip self
            int ni = x + i, nj = y + j;
            if (ni >= 0 && ni < HEIGHT && nj >= 0 && nj < WIDTH) {
                if (grid[ni][nj] == ALIVE) count++;
            }
        }
    }
    return count;
}