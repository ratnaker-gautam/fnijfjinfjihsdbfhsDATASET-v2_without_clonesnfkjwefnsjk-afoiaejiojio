//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// Function Declarations
void initialize(char grid[HEIGHT][WIDTH]);
void display(char grid[HEIGHT][WIDTH]);
void update(char grid[HEIGHT][WIDTH]);
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the grid
    initialize(grid);
    
    // Set a specific starting configuration (Glider)
    grid[1][2] = '#';
    grid[2][3] = '#';
    grid[3][1] = '#';
    grid[3][2] = '#';
    grid[3][3] = '#';

    while (1) {
        // Display the current state
        display(grid);
        
        // Update the grid for the next generation
        update(grid);
        
        // Sleep for a short duration to visualize changes
        usleep(200000); // 200 milliseconds
    }
    
    return 0;
}

// Function to initialize grid with dead cells
void initialize(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
}

// Function to display the grid
void display(char grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the console for a fresh display
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("Press Ctrl+C to exit.\n");
}

// Function to update the grid based on the Game of Life rules
void update(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(grid, i, j);
            
            if (grid[i][j] == '#' && (neighbors < 2 || neighbors > 3)) {
                newGrid[i][j] = ' '; // Cell dies
            } else if (grid[i][j] == ' ' && neighbors == 3) {
                newGrid[i][j] = '#'; // Cell comes to life
            } else {
                newGrid[i][j] = grid[i][j]; // Stays the same
            }
        }
    }
    
    // Copy the new grid back to the original grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

// Function to count the number of living neighbors around a cell
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int nx = x + dx;
            int ny = y + dy;

            // Check for boundary conditions
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                if (grid[nx][ny] == '#') {
                    count++;
                }
            }
        }
    }
    return count;
}