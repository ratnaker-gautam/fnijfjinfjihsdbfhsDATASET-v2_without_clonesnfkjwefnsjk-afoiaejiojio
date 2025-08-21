//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Structure to represent a cell in the grid
typedef struct cell {
    int x;  // Position of the cell in the grid
    int y;  // Position of the cell in the grid
    int state; // State of the cell (0 = dead, 1 = alive)
} cell_t;

// Array to store the grid of cells
cell_t grid[WIDTH][HEIGHT];

// Function to initialize the grid with random values
void init_grid() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            if (rand() % 2) {
                grid[i][j].state = 1; // Alive
            } else {
                grid[i][j].state = 0; // Dead
            }
        }
    }
}

// Function to draw the grid
void draw_grid() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid[i][j].state == 1) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

// Function to update the grid based on the rules of the Game of Life
void update_grid() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // Check the neighbors of the current cell
            int count = 0;
            if (i - 1 >= 0 && grid[i - 1][j].state == 1) {
                count++;
            }
            if (i + 1 < WIDTH && grid[i + 1][j].state == 1) {
                count++;
            }
            if (j - 1 >= 0 && grid[i][j - 1].state == 1) {
                count++;
            }
            if (j + 1 < HEIGHT && grid[i][j + 1].state == 1) {
                count++;
            }
            
            // Update the current cell based on the number of alive neighbors
            if (count < 2) {
                grid[i][j].state = 0; // If fewer than 2 alive neighbors, cell dies
            } else if (count > 3) {
                grid[i][j].state = 0; // If more than 3 alive neighbors, cell dies
            } else {
                grid[i][j].state = 1; // If 2 or 3 alive neighbors, cell stays alive
            }
        }
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    init_grid();
    draw_grid();
    
    for (int i = 0; i < 100; i++) {
        update_grid();
        draw_grid();
        sleep(1); // Wait for 1 second before updating again
    }
    
    return 0;
}