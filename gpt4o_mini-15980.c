//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

// Directions for moving in the maze
const int directions[4][2] = {
    {0, 2}, // Down
    {2, 0}, // Right
    {0, -2}, // Up
    {-2, 0} // Left
};

// Function prototypes
void initializeMaze(int maze[HEIGHT][WIDTH]);
void carvePath(int maze[HEIGHT][WIDTH], int x, int y);
void printMaze(int maze[HEIGHT][WIDTH]);

int main() {
    int maze[HEIGHT][WIDTH];

    // Initialize random seed
    srand(time(NULL));

    // Initialize the maze
    initializeMaze(maze);
    
    // Start carving the maze from the first cell
    carvePath(maze, 1, 1);

    // Printing the generated maze
    printMaze(maze);

    return 0;
}

// Initialize the maze with walls (1) and paths (0)
void initializeMaze(int maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = 1; // Set all cells to walls
        }
    }

    // Set starting position as a path
    maze[1][1] = 0;
}

// Carve the path in the maze recursively
void carvePath(int maze[HEIGHT][WIDTH], int x, int y) {
    int neighbors[4][2];
    int count = 0;

    // Check valid neighbors
    for (int d = 0; d < 4; d++) {
        int nx = x + directions[d][0];
        int ny = y + directions[d][1];

        // Check if the neighbor is within bounds and is a wall
        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == 1) {
            neighbors[count][0] = nx;
            neighbors[count][1] = ny;
            count++;
        }
    }

    // Shuffle neighbors
    for (int i = 0; i < count; i++) {
        int j = rand() % count;
        int temp[2] = {neighbors[i][0], neighbors[i][1]};
        neighbors[i][0] = neighbors[j][0];
        neighbors[i][1] = neighbors[j][1];
        neighbors[j][0] = temp[0];
        neighbors[j][1] = temp[1];
    }

    // Visit each neighbor
    for (int i = 0; i < count; i++) {
        int nx = neighbors[i][0];
        int ny = neighbors[i][1];
        
        // Carve a path in between
        if (maze[ny][nx] == 1) {
            maze[ny][nx] = 0; // Mark the neighboring cell as a path
            maze[y + (ny - y) / 2][x + (nx - x) / 2] = 0; // Remove the wall between

            // Recursively carve from the neighbor
            carvePath(maze, nx, ny);
        }
    }
}

// Print the maze to the console
void printMaze(int maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == 1) {
                printf("█"); // Wall
            } else {
                printf(" "); // Path
            }
        }
        printf("\n");
    }
}