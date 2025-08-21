//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// Directions array, representing movements
const int directions[4][2] = {
    {0, 1},   // Right
    {1, 0},   // Down
    {0, -1},  // Left
    {-1, 0}   // Up
};

// Maze cell states
#define WALL '#'
#define PATH ' '
#define VISITED '.'

// Function to initialize the maze with walls
void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;  // Fill maze with walls
        }
    }
}

// Function to display the maze
void displayMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

// Function to check if a cell is valid and can be passed
int isValid(int x, int y, char maze[HEIGHT][WIDTH]) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return 0;
    return maze[y][x] == WALL; // can dig through a wall
}

// Recursive function to generate the maze
void generateMaze(int x, int y, char maze[HEIGHT][WIDTH]) {
    maze[y][x] = PATH; // Carve out a path

    // Shuffle the directions array for randomness
    int dir[4] = {0, 1, 2, 3};
    for (int i = 3; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = dir[i];
        dir[i] = dir[j];
        dir[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[dir[i]][0] * 2;
        int newY = y + directions[dir[i]][1] * 2;
        if (isValid(newX, newY, maze)) {
            maze[y + directions[dir[i]][1]][x + directions[dir[i]][0]] = PATH; // Dig between
            generateMaze(newX, newY, maze); // Go deeper
        }
    }
}

// Main function
int main() {
    srand(time(NULL));  // Seed for randomness
    char maze[HEIGHT][WIDTH];

    initializeMaze(maze);  // Prepare the maze
    generateMaze(1, 1, maze);  // Start generation from (1,1)

    maze[0][1] = 'S'; // Starting point
    maze[HEIGHT - 1][WIDTH - 2] = 'E'; // Ending point

    displayMaze(maze); // Output the final maze

    return 0;
}