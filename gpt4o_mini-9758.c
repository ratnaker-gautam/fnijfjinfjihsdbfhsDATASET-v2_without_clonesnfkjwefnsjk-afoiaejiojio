//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Directions vectors for moving through the maze
int direction[4][2] = {
    {0, 2},   // Down
    {2, 0},   // Right
    {0, -2},  // Up
    {-2, 0}   // Left
};

// Cell status
#define WALL '#'
#define SPACE ' '

char maze[HEIGHT][WIDTH];

// Function to initialize the maze with walls
void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }
}

// Function to check if a cell is within bounds
int isInBounds(int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT);
}

// Function to check if the cell is a wall
int isWall(int x, int y) {
    return maze[y][x] == WALL;
}

// Recursive backtracking function to create the maze
void generateMaze(int x, int y) {
    maze[y][x] = SPACE; // Mark the current cell as a space

    // Shuffle directions for randomness
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = direction[i][0];
        int tempY = direction[i][1];
        direction[i][0] = direction[j][0];
        direction[i][1] = direction[j][1];
        direction[j][0] = tempX;
        direction[j][1] = tempY;
    }

    // Explore each direction
    for (int i = 0; i < 4; i++) {
        int nextX = x + direction[i][0];
        int nextY = y + direction[i][1];
        int wallX = x + direction[i][0] / 2;
        int wallY = y + direction[i][1] / 2;

        // Check if this cell is a wall and in bounds
        if (isInBounds(nextX, nextY) && isWall(nextX, nextY)) {
            maze[wallY][wallX] = SPACE; // Break the wall
            generateMaze(nextX, nextY); // Recur for the next cell
        }
    }
}

// Function to print the maze
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initializeMaze(); // Prepare the maze
    generateMaze(1, 1); // Start the maze generation process
    printMaze(); // Output the maze to console

    return 0;
}