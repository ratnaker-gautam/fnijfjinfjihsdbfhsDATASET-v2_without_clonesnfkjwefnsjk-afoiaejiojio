//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// Maze representation
int maze[HEIGHT][WIDTH];

// Visited cells
int visited[HEIGHT][WIDTH];

// Directions
int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};

// Stack for DFS
int stackX[1000];
int stackY[1000];
int stackTop = 0;

// Generate maze using DFS
void generateMaze() {
    // Initialize maze
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1; // Wall
            visited[i][j] = 0;
        }
    }

    // Random starting cell
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    // Push starting cell to stack
    stackX[stackTop] = x;
    stackY[stackTop] = y;
    stackTop++;
    visited[y][x] = 1;

    // Repeat until stack is empty
    while (stackTop > 0) {
        // Pop cell from stack
        x = stackX[--stackTop];
        y = stackY[stackTop];

        // Mark cell as part of maze
        maze[y][x] = 0;

        // Try all four directions
        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            // Check if cell is valid and unvisited
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !visited[ny][nx]) {
                // Push cell to stack
                stackX[stackTop] = nx;
                stackY[stackTop] = ny;
                stackTop++;
                visited[ny][nx] = 1;
            }
        }
    }
}

// Print maze
void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Generate maze
    generateMaze();

    // Print maze
    printMaze();

    return 0;
}