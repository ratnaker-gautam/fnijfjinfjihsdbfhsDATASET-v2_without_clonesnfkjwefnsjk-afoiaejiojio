//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Structure to represent a cell in the maze
typedef struct {
    int x, y;
} Cell;

// Function prototypes
void initializeMaze(int maze[HEIGHT][WIDTH]);
void generateMaze(int maze[HEIGHT][WIDTH]);
void carvePath(int maze[HEIGHT][WIDTH], Cell start);
void displayMaze(int maze[HEIGHT][WIDTH]);
int isValidCell(int maze[HEIGHT][WIDTH], int x, int y);

int main() {
    int maze[HEIGHT][WIDTH];
    
    srand(time(NULL)); // Seed random number generator
    initializeMaze(maze);
    generateMaze(maze);
    displayMaze(maze);
    
    return 0;
}

// Initialize the maze with walls
void initializeMaze(int maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Set walls on the edges and along the borders
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = 1; // 1 represents a wall
            } else {
                maze[y][x] = 0; // 0 represents a path
            }
        }
    }
}

// Generate the maze using depth-first search
void generateMaze(int maze[HEIGHT][WIDTH]) {
    Cell start = {1, 1}; // Start carving the maze from this cell
    carvePath(maze, start);
}

// Carve paths in the maze
void carvePath(int maze[HEIGHT][WIDTH], Cell current) {
    int directions[4][2] = { { 0, 2 }, { 2, 0 }, { 0, -2 }, { -2, 0 } };
    
    // Shuffle directions for randomness
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp[0];
        directions[j][1] = temp[1];
    }

    // Visit each direction
    for (int i = 0; i < 4; i++) {
        int dx = directions[i][0];
        int dy = directions[i][1];
        int newX = current.x + dx;
        int newY = current.y + dy;

        // Check if the new cell is valid
        if (isValidCell(maze, newX, newY)) {
            // Carve the path
            maze[current.y + dy / 2][current.x + dx / 2] = 0;
            maze[newY][newX] = 0;

            // Recursively carve paths from the new cell
            Cell next = { newX, newY };
            carvePath(maze, next);
        }
    }
}

// Check if the next cell to carve is valid
int isValidCell(int maze[HEIGHT][WIDTH], int x, int y) {
    return (x > 0 && y > 0 && x < WIDTH && y < HEIGHT && maze[y][x] == 0);
}

// Display the generated maze
void displayMaze(int maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == 1) {
                printf("#"); // Wall
            } else {
                printf(" "); // Path
            }
        }
        printf("\n");
    }
}