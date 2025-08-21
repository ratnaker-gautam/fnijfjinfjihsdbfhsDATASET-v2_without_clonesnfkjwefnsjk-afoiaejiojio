//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define PATH ' '
#define WALL '#'
#define START 'S'
#define END 'E'

// Maze structure
typedef struct {
    char grid[HEIGHT][WIDTH];
    int startX, startY;
    int endX, endY;
} Maze;

// Function prototypes
void initializeMaze(Maze* maze);
void generateMaze(Maze* maze);
void displayMaze(const Maze* maze);
void depthFirstSearch(Maze* maze, int x, int y);

// Main function
int main() {
    srand(time(NULL)); // Seed for random number generation

    Maze maze;
    initializeMaze(&maze);
    generateMaze(&maze);
    displayMaze(&maze);
    depthFirstSearch(&maze, maze.startX, maze.startY);

    return 0;
}

// Initialize the maze with walls and a clear path
void initializeMaze(Maze* maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze->grid[y][x] = WALL; // Fill the maze with walls
        }
    }
    maze->startX = 1; // Starting position
    maze->startY = 1;
    maze->endX = WIDTH - 2; // Ending position
    maze->endY = HEIGHT - 2;
    maze->grid[maze->startY][maze->startX] = START;
    maze->grid[maze->endY][maze->endX] = END;
}

// Basic maze generation using recursive backtracking
void generateMaze(Maze* maze) {
    for (int y = 1; y < HEIGHT - 1; y += 2) {
        for (int x = 1; x < WIDTH - 1; x += 2) {
            maze->grid[y][x] = PATH; // Create paths in the maze
            if (x > 1) {
                // Randomly create walls
                if (rand() % 2) {
                    maze->grid[y][x - 1] = PATH; // Remove wall
                }
            }
            if (y > 1) {
                if (rand() % 2) {
                    maze->grid[y - 1][x] = PATH; // Remove wall
                }
            }
        }
    }
}

// Display the maze in the console
void displayMaze(const Maze* maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze->grid[y][x]);
        }
        putchar('\n');
    }
}

// Depth-first search to find a path from start to end
void depthFirstSearch(Maze* maze, int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || maze->grid[y][x] == WALL) {
        return; // Out of bounds or hit a wall
    }

    if (maze->grid[y][x] == END) {
        printf("Found the exit at (%d, %d)!\n", x, y);
        return;
    }

    if (maze->grid[y][x] == PATH || maze->grid[y][x] == START) {
        maze->grid[y][x] = '.';

        // Explore neighbors
        depthFirstSearch(maze, x + 1, y);
        depthFirstSearch(maze, x - 1, y);
        depthFirstSearch(maze, x, y + 1);
        depthFirstSearch(maze, x, y - 1);
    }
}