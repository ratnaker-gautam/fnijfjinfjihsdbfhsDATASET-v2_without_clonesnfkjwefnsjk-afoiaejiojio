//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

// Function prototypes
void printMaze(int maze[SIZE][SIZE]);
int findPath(int maze[SIZE][SIZE], int x, int y, int path[SIZE][SIZE]);

// Directions for moving in the maze: right, down, left, up
int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

// Entry point
int main() {
    int maze[SIZE][SIZE] = {
        {1, 0, 0, 1, 1, 0, 1, 1, 0, 1},
        {1, 1, 0, 1, 0, 0, 1, 0, 1, 1},
        {0, 0, 0, 0, 1, 0, 1, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 0, 1},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
        {1, 1, 1, 1, 0, 1, 1, 1, 1, 1},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 1, 1, 1, 0, 1},
        {1, 1, 1, 1, 1, 0, 0, 0, 0, 0}
    };

    int path[SIZE][SIZE] = {0}; // To track the path

    printf("Maze:\n");
    printMaze(maze);
    
    if (findPath(maze, 0, 0, path)) {
        printf("\nPath found:\n");
        printMaze(path);
    } else {
        printf("\nNo path found!\n");
    }
    
    return 0;
}

// Function to print the maze
void printMaze(int maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (maze[i][j] == 1) 
                printf(" . "); // Open path
            else if (maze[i][j] == 2)
                printf(" X "); // Path found
            else 
                printf(" # "); // Wall
        }
        printf("\n");
    }
}

// Recursive function to find the path through the maze
int findPath(int maze[SIZE][SIZE], int x, int y, int path[SIZE][SIZE]) {
    // Check if the position is out of bounds, or a wall, or already visited
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE || maze[x][y] == 0 || path[x][y] == 2) {
        return 0; // Invalid position
    }

    // Mark the cell as part of the path
    path[x][y] = 2; // 2 indicates part of the path

    // If we reach the bottom right corner
    if (x == SIZE - 1 && y == SIZE - 1) {
        return 1; // Path to exit found
    }

    // Try all 4 directions
    for (int i = 0; i < 4; i++) {
        int nextX = x + directions[i][0];
        int nextY = y + directions[i][1];
        if (findPath(maze, nextX, nextY, path)) {
            return 1; // If path is found, return
        }
    }

    // Backtrack: unmark the current cell if no path was found
    path[x][y] = 0;
    return 0; // No valid path found 
}