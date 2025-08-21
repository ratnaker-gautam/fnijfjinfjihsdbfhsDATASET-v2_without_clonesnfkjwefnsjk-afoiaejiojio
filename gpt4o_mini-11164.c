//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Maze elements
#define EMPTY ' '
#define WALL '#'
#define VISITED '.'

// Directions for moving in the maze: right, down, left, up
int directions[4][2] = { {0, 2}, {2, 0}, {0, -2}, {-2, 0} };

// Function declarations
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y);
void printMaze(char maze[HEIGHT][WIDTH]);
int isSafe(char maze[HEIGHT][WIDTH], int x, int y);

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Initialize maze with walls
    char maze[HEIGHT][WIDTH];
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            maze[i][j] = (i % 2 == 0 || j % 2 == 0) ? WALL : EMPTY;
        }
    }

    // Start generating the maze from a random position
    int startX = 1 + (rand() % ((WIDTH - 2) / 2)) * 2;
    int startY = 1 + (rand() % ((HEIGHT - 2) / 2)) * 2;

    maze[startY][startX] = EMPTY; // Mark the starting point as empty
    generateMaze(maze, startX, startY);

    // Print the resulting maze
    printMaze(maze);
    return 0;
}

// Recursive function to generate the maze
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    // Randomize the order of directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    // Explore each direction
    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];

        if (isSafe(maze, nx, ny)) {
            maze[ny][nx] = EMPTY; // Remove the wall
            maze[y + (ny - y) / 2][x + (nx - x) / 2] = EMPTY; // Create a path
            generateMaze(maze, nx, ny); // Recur
        }
    }
}

// Function to check if the next position is safe (inside boundaries and empty)
int isSafe(char maze[HEIGHT][WIDTH], int x, int y) {
    if (x < 1 || x >= WIDTH - 1 || y < 1 || y >= HEIGHT - 1) {
        return 0; // Out of bounds
    }
    int count = 0; // Count how many walls around (to prevent dead ends)
    for (int i = 0; i < 4; i++) {
        int checkX = x + (i % 2 == 0 ? i - 1 : 0);
        int checkY = y + (i % 2 == 1 ? i - 2 : 0);
        if (maze[checkY][checkX] == EMPTY) {
            count++;
        }
    }
    return count < 2; // Allow moving to a cell with less than 2 adjacent empty spaces
}

// Function to print the maze
void printMaze(char maze[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n'); // New line after each row
    }
}