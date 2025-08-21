//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y; // Position of the cell
} Cell;

void initializeMaze(char maze[HEIGHT][WIDTH]);
void carvePath(char maze[HEIGHT][WIDTH], int x, int y);
void displayMaze(char maze[HEIGHT][WIDTH]);
int isInBounds(int x, int y);
int hasUnvisitedNeighbors(char maze[HEIGHT][WIDTH], int x, int y);

int main() {
    char maze[HEIGHT][WIDTH];

    srand(time(NULL)); // Seed the random number generator.
    initializeMaze(maze);
    carvePath(maze, 1, 1); // Start carving from the first cell inside the maze.
    displayMaze(maze); // Display the generated maze.

    return 0;
}

// Initializes the maze with walls and spaces.
void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL; // Create walls
            } else {
                maze[y][x] = PATH; // Create paths
            }
        }
    }
}

// Carves paths in the maze using recursive backtracking.
void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4] = {0, 1, 2, 3}; // Directions: 0=up, 1=down, 2=left, 3=right
    int temp;

    // Shuffle the directions for randomness
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = directions[i];
        int nx = x, ny = y;

        // Determine the new cell based on the direction
        if (dir == 0) ny -= 2; // up
        else if (dir == 1) ny += 2; // down
        else if (dir == 2) nx -= 2; // left
        else if (dir == 3) nx += 2; // right

        // Check if the new coordinates are in bounds
        if (isInBounds(nx, ny) && maze[ny][nx] == PATH) {
            // Remove wall between the current cell and the new cell
            maze[y + (ny - y) / 2][x + (nx - x) / 2] = PATH;
            carvePath(maze, nx, ny); // Recursively carve from the new cell
        }
    }
}

// Displays the maze to the console.
void displayMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]); // Print each character
        }
        putchar('\n'); // New line after each row
    }
}

// Checks if the given coordinates are within the maze boundaries.
int isInBounds(int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT);
}

// Checks if a cell has unvisited neighbors for the carving process.
int hasUnvisitedNeighbors(char maze[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    if (isInBounds(x, y - 2) && maze[y - 2][x] == PATH) count++; // up
    if (isInBounds(x, y + 2) && maze[y + 2][x] == PATH) count++; // down
    if (isInBounds(x - 2, y) && maze[y][x - 2] == PATH) count++; // left
    if (isInBounds(x + 2, y) && maze[y][x + 2] == PATH) count++; // right
    return count;
}