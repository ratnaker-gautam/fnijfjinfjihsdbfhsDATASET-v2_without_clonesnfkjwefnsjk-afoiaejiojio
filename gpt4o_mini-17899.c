//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21 // Must be odd
#define HEIGHT 21 // Must be odd

// Direction vectors for moving in the maze
int directions[4][2] = {
    {0, 2},   // Down
    {2, 0},   // Right
    {0, -2},  // Up
    {-2, 0}   // Left
};

// Maze grid
char maze[HEIGHT][WIDTH];

// Function prototypes
void initializeMaze();
void carveMaze(int x, int y);
void displayMaze();

int main() {
    srand(time(0)); // Seed random number generator
    initializeMaze();
    carveMaze(1, 1); // Start carving from (1, 1)
    displayMaze();
    return 0;
}

// Initialize the maze with walls and paths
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

// Carve a maze using depth-first search
void carveMaze(int x, int y) {
    // Shuffle directions for random path generation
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
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];

        // Check bounds and whether the path is clear
        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == ' ') {
            maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = ' '; // Carve path
            carveMaze(nx, ny); // Recursive call
        }
    }
}

// Display the maze
void displayMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}