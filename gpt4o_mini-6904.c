//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void initialize_grid(int grid[HEIGHT][WIDTH]);
void display_grid(int grid[HEIGHT][WIDTH]);
void update_grid(int grid[HEIGHT][WIDTH]);
int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y);

int main() {
    int grid[HEIGHT][WIDTH];
    char command;

    // Initialize the grid with a pattern
    initialize_grid(grid);

    printf("Welcome to the Garden Plot Simulation!\n");
    printf("Press 'n' for next generation, 'q' to quit.\n");
    
    while (1) {
        display_grid(grid);
        printf("Command: ");
        scanf(" %c", &command);

        if (command == 'n') {
            update_grid(grid);
            usleep(500000); // Pause for half a second to visualize changes
        } else if (command == 'q') {
            break;
        } else {
            printf("Invalid command! Use 'n' to advance or 'q' to quit.\n");
        }
    }

    printf("Thank you for playing the Garden Plot Simulation. Goodbye!\n");
    return 0;
}

void initialize_grid(int grid[HEIGHT][WIDTH]) {
    // Set up some initial conditions for a 'Garden'
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;  // Initialize all cells to dead (0)
        }
    }

    // Create a initial pattern resembling flowers (cells alive)
    grid[9][9] = 1; grid[9][10] = 1; grid[10][10] = 1; 
    grid[8][9] = 1; grid[7][10] = 1; grid[10][8] = 1;
    grid[10][9] = 1; grid[9][8] = 1; grid[9][11] = 1;

    // You can customize the initial configuration above
}

void display_grid(int grid[HEIGHT][WIDTH]) {
    system("clear"); // Use "cls" if on Windows
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("🌼 "); // Flower represents a live cell
            } else {
                printf("🌱 "); // Grass represents a dead cell
            }
        }
        printf("\n");
    }
}

void update_grid(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH] = {0};

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == 1) { // Cell is currently alive
                new_grid[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else { // Cell is currently dead
                new_grid[i][j] = (neighbors == 3) ? 1 : 0;
            }
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j]; // Update the grid to new state
        }
    }
}

int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int ni = x + i, nj = y + j;
            if (ni >= 0 && ni < HEIGHT && nj >= 0 && nj < WIDTH) {
                count += grid[ni][nj]; // Count alive neighbors
            }
        }
    }
    return count;
}