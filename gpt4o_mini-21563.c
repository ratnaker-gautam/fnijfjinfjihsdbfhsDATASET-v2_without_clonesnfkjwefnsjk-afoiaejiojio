//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21  // Width of the maze
#define HEIGHT 21 // Height of the maze

// Directions for moving in the maze
typedef struct {
    int x, y;
} Direction;

Direction directions[4] = {
    { 0, 2 },  // Up
    { 2, 0 },  // Right
    { 0,-2 },  // Down
    {-2, 0 }   // Left
};

char maze[HEIGHT][WIDTH];

// Function Prototypes
void initializeMaze();
void carveMaze(int x, int y);
void printMaze();

int main() {
    srand(time(NULL));  // Seed random number generator
    initializeMaze();
    carveMaze(1, 1);  // Start carving the maze from (1, 1)
    printMaze();
    return 0;
}

// Function to initialize the maze with walls
void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 1 && j % 2 == 1) {
                maze[i][j] = ' '; // Paths
            } else {
                maze[i][j] = '#'; // Walls
            }
        }
    }
}

// Function to randomly shuffle directions
void shuffleDirections() {
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        Direction temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }
}

// Function to carve paths in the maze using recursive backtracking
void carveMaze(int x, int y) {
    shuffleDirections(); // Randomize the order of directions
    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i].x;
        int ny = y + directions[i].y;

        // Check bounds and if the new position is a wall
        if (nx > 0 && ny > 0 && nx < HEIGHT && ny < WIDTH && maze[nx][ny] == '#') {
            maze[nx][ny] = ' '; // Carve out a path
            maze[x + directions[i].x / 2][y + directions[i].y / 2] = ' '; // Connect the paths
            carveMaze(nx, ny); // Recursively carve the maze
        }
    }
}

// Function to print the generated maze
void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}