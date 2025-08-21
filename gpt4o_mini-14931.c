//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21 // Width of the maze
#define HEIGHT 21 // Height of the maze

// Directions for movement: up, down, left, right
int dx[4] = {0, 0, -1, 1};
int dy[4] = {-1, 1, 0, 0};

// Maze generation using Recursive Backtracking
void generateMaze(int maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4] = {0, 1, 2, 3};
    
    // Randomly shuffle directions for randomness
    for (int i = 3; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = directions[i];
        int nx = x + dx[dir] * 2;
        int ny = y + dy[dir] * 2;

        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == 0) {
            maze[ny][nx] = 1;          // Mark the cell as part of the maze
            maze[y + dy[dir]][x + dx[dir]] = 1; // Create a path
            generateMaze(maze, nx, ny); // Continue to generate maze recursively
        }
    }
}

// Function to display the maze
void displayMaze(int maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == 0) {
                printf("█"); // Wall
            } else {
                printf(" "); // Path
            }
        }
        printf("\n");
    }
}

// Main function to execute the maze generation
int main() {
    srand(time(NULL)); // Seed the random number generator

    int maze[HEIGHT][WIDTH] = {0}; // Initialize maze to all walls

    // Set the starting point
    maze[1][1] = 1;
    generateMaze(maze, 1, 1); // Start maze generation

    // Display the generated maze
    displayMaze(maze);

    return 0;
}