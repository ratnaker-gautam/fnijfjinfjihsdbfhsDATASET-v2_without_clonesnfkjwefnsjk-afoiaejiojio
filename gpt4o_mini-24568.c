//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Maze representation: 0 is a path, 1 is a wall
int maze[HEIGHT][WIDTH];

// Directions for movement: Up, Down, Left, Right
int dRow[] = {-2, 2, 0, 0};
int dCol[] = {0, 0, -2, 2};

// Function to initialize the maze with walls
void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1; // Fill maze with walls
        }
    }
}

// Function to print the maze to the console
void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#"); // Wall
            } else {
                printf(" "); // Path
            }
        }
        printf("\n");
    }
}

// Utility function to check if the next cell is valid
int isValid(int row, int col) {
    return (row > 0 && row < HEIGHT && col > 0 && col < WIDTH && maze[row][col] == 1);
}

// Function to carve out paths in the maze
void carvePath(int row, int col) {
    maze[row][col] = 0; // Mark the current cell as a path
    int direction[4] = {0, 1, 2, 3};
    
    // Shuffle the directions
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp = direction[i];
        direction[i] = direction[r];
        direction[r] = temp;
    }
    
    // Attempt to move in each direction
    for (int i = 0; i < 4; i++) {
        int newRow = row + dRow[direction[i]];
        int newCol = col + dCol[direction[i]];

        if (isValid(newRow, newCol)) {
            maze[row + dRow[direction[i]] / 2][col + dCol[direction[i]] / 2] = 0; // Carve a path in-between
            carvePath(newRow, newCol); // Recur
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initializeMaze(); // Initialize the maze with walls

    // Start carving paths from a random position
    int startRow = rand() % (HEIGHT / 2) * 2 + 1; // Ensure it's odd
    int startCol = rand() % (WIDTH / 2) * 2 + 1; // Ensure it's odd
    carvePath(startRow, startCol); // Start carving

    // Print the generated maze
    printMaze();
    
    return 0;
}