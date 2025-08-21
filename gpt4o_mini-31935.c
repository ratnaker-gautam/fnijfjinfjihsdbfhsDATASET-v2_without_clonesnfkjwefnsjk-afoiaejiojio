//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21  // Width of the maze
#define HEIGHT 21 // Height of the maze

// Directions for exploring the maze
int directions[4][2] = {
    {1, 0},  // Down
    {0, 1},  // Right
    {-1, 0}, // Up
    {0, -1}  // Left
};

// Maze structure
char maze[HEIGHT][WIDTH];

// Function prototypes
void initializeMaze();
void carvePath(int x, int y);
void printMaze();
int isWithinBounds(int x, int y);
int isCellVisited(int x, int y);

int main() {
    srand(time(NULL)); // Seed random number generator
    initializeMaze();
    carvePath(1, 1); // Start carving the path from (1, 1)
    printMaze();     // Print the generated maze
    return 0;
}

// Initialize the maze with walls and an entry point
void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y % 2 == 1 && x % 2 == 1) {
                maze[y][x] = ' '; // Create paths
            } else {
                maze[y][x] = '#'; // Create walls
            }
        }
    }
    // Create entry and exit points
    maze[1][1] = ' '; // Entry point
    maze[HEIGHT - 2][WIDTH - 2] = ' '; // Exit point
}

// Check if the specified coordinates are within bounds
int isWithinBounds(int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT);
}

// Check if the cell has been visited
int isCellVisited(int x, int y) {
    return (maze[y][x] == ' ');
}

// Carve a path through the maze using recursive backtracking
void carvePath(int x, int y) {
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int randIndex = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[randIndex][0];
        directions[i][1] = directions[randIndex][1];
        directions[randIndex][0] = tempX;
        directions[randIndex][1] = tempY;
    }

    // Explore all 4 directions
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][1] * 2;
        int newY = y + directions[i][0] * 2;

        if (isWithinBounds(newX, newY) && !isCellVisited(newX, newY)) {
            maze[y + directions[i][0]][x + directions[i][1]] = ' '; // Carve a path
            maze[newY][newX] = ' '; // Carve a new cell
            carvePath(newX, newY); // Recur
        }
    }
}

// Print the maze to the console
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}