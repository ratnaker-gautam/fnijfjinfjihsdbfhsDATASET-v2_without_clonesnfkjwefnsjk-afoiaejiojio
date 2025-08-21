//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21 // Width of the maze (must be odd)
#define HEIGHT 21 // Height of the maze (must be odd)

char maze[HEIGHT][WIDTH];

// Function declarations
void initializeMaze();
void generateMaze(int x, int y);
void printMaze();

int main() {
    srand(time(NULL)); // Seed the random number generator

    initializeMaze();
    generateMaze(1, 1); // Start the maze generation from the initial position
    printMaze(); // Print the generated maze

    return 0;
}

// Initialize the maze with walls
void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#'; // Wall
            } else {
                maze[y][x] = ' '; // Path
            }
        }
    }
}

// Generate the maze using recursive backtracking
void generateMaze(int x, int y) {
    int directions[4][2] = {
        {2, 0},   // Move down
        {-2, 0},  // Move up
        {0, 2},   // Move right
        {0, -2}   // Move left
    };

    // Shuffle directions for randomness
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    // Explore each direction
    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][1];
        int ny = y + directions[i][0];

        // Check bounds and whether the new cell is a wall
        if (nx > 0 && nx < HEIGHT && ny > 0 && ny < WIDTH && maze[nx][ny] == ' ') {
            maze[y + directions[i][0] / 2][x + directions[i][1] / 2] = ' '; // Create a passage
            generateMaze(nx, ny); // Continue the recursive path generation
        }
    }
}

// Print the generated maze
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}