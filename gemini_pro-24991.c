//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAZE_SIZE 10
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Function prototypes
int generateMaze(int maze[MAZE_SIZE][MAZE_SIZE]);
void printMaze(int maze[MAZE_SIZE][MAZE_SIZE]);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the maze
    int maze[MAZE_SIZE][MAZE_SIZE];
    generateMaze(maze);

    // Print the maze
    printMaze(maze);

    return 0;
}

// Function to generate a maze
int generateMaze(int maze[MAZE_SIZE][MAZE_SIZE]) {
    // Initialize the maze to all walls
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = 1;
        }
    }

    // Set the starting point
    int x = 0;
    int y = 0;

    // Recursively carve the maze
    carveMaze(maze, x, y);

    return 0;
}

// Function to carve the maze
int carveMaze(int maze[MAZE_SIZE][MAZE_SIZE], int x, int y) {
    // If we are at the end of the maze, return
    if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
        return 0;
    }

    // Mark the current cell as visited
    maze[x][y] = 0;

    // Choose a random direction to carve
    int direction = rand() % 4;

    // Carve the maze in the chosen direction
    switch (direction) {
        case NORTH:
            if (x > 0 && maze[x - 1][y] == 1) {
                carveMaze(maze, x - 1, y);
            }
            break;
        case EAST:
            if (y < MAZE_SIZE - 1 && maze[x][y + 1] == 1) {
                carveMaze(maze, x, y + 1);
            }
            break;
        case SOUTH:
            if (x < MAZE_SIZE - 1 && maze[x + 1][y] == 1) {
                carveMaze(maze, x + 1, y);
            }
            break;
        case WEST:
            if (y > 0 && maze[x][y - 1] == 1) {
                carveMaze(maze, x, y - 1);
            }
            break;
    }

    return 0;
}

// Function to print the maze
void printMaze(int maze[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}