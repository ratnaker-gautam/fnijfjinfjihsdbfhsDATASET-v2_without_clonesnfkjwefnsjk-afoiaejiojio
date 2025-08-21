//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Define the maze structure
char maze[HEIGHT][WIDTH];

// Directions for moving in the maze: up, down, left, right
int dirX[] = {0, 0, -1, 1};
int dirY[] = {-1, 1, 0, 0};

// Function to initialize the maze with walls
void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = '#'; // Wall
            } else {
                maze[i][j] = ' '; // Path
            }
        }
    }
}

// Function to check if a cell can be visited
int canVisit(int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT && maze[y][x] == ' ');
}

// Function to carve a path in the maze
void carveMaze(int x, int y) {
    // Randomly shuffle the directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tmpX = dirX[i];
        int tmpY = dirY[i];
        dirX[i] = dirX[j];
        dirY[i] = dirY[j];
        dirX[j] = tmpX;
        dirY[j] = tmpY;
    }

    for (int dir = 0; dir < 4; dir++) {
        int nx = x + dirX[dir] * 2;
        int ny = y + dirY[dir] * 2;

        if (canVisit(nx, ny)) {
            // Carve the path
            maze[y + dirY[dir]][x + dirX[dir]] = ' ';
            maze[ny][nx] = ' ';
            carveMaze(nx, ny);
        }
    }
}

// Function to print the maze
void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    initializeMaze(); // Initialize the maze
    carveMaze(1, 1); // Start carving from the initial position
    printMaze(); // Print the generated maze

    return 0;
}