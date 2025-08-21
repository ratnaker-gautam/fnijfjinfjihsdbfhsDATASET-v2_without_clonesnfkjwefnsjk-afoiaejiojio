//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21 // Maze width must be odd
#define HEIGHT 21 // Maze height must be odd

// Direction offsets
int dirX[4] = { -2, 2, 0, 0 };
int dirY[4] = { 0, 0, -2, 2 };

// Maze grid
char maze[HEIGHT][WIDTH];

// Function declarations
void initializeMaze();
void carveMaze(int x, int y);
void printMaze();

int main() {
    srand(time(NULL)); // Seed the random number generator
    initializeMaze();
    carveMaze(1, 1); // Start carving from the first cell
    printMaze(); // Print the completed maze
    return 0;
}

// Initializes the maze with walls
void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = '#'; // Fill with walls
        }
    }
}

// Carves the maze using depth-first search
void carveMaze(int x, int y) {
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % (4 - i) + i; // Random index for shuffling
        int tempX = dirX[i], tempY = dirY[i];
        dirX[i] = dirX[j];
        dirY[i] = dirY[j];
        dirX[j] = tempX;
        dirY[j] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + dirX[i];
        int newY = y + dirY[i];

        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == '#') {
            maze[newY][newX] = ' '; // Carve out the path
            maze[y + dirY[i] / 2][x + dirX[i] / 2] = ' '; // Carve the passage

            carveMaze(newX, newY); // Recursively carve the maze
        }
    }
}

// Prints the generated maze to the console
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}