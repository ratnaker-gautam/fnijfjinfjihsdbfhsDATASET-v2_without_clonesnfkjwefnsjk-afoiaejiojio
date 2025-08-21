//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: peaceful
#include <stdio.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10

// Maze representation using a 2D array
int maze[HEIGHT][WIDTH] = {
    {1, 0, 1, 1, 1, 1, 1, 0, 0, 1},
    {1, 0, 0, 0, 1, 0, 1, 0, 1, 1},
    {1, 1, 1, 0, 1, 0, 1, 0, 0, 1},
    {0, 0, 1, 0, 0, 0, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 0, 0, 0, 1, 0},
    {1, 0, 0, 1, 1, 1, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 0, 1},
    {1, 1, 1, 1, 0, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 1}
};

// Directions for moving in the maze
int dir[4][2] = {
    {0, 1},  // Move Right
    {1, 0},  // Move Down
    {0, -1}, // Move Left
    {-1, 0}  // Move Up
};

// Function to print the maze
void printMaze(int maze[HEIGHT][WIDTH], int path[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (path[i][j] == 1) {
                printf(". "); // Path
            } else if (maze[i][j] == 1) {
                printf("# "); // Wall
            } else {
                printf("  "); // Open space
            }
        }
        printf("\n");
    }
}

// Recursive function to find the path through the maze
bool findPath(int x, int y, int path[HEIGHT][WIDTH]) {
    // Check if we're out of bounds
    if (x < 0 || y < 0 || x >= HEIGHT || y >= WIDTH) {
        return false;
    }
    
    // Check if we hit a wall or visited cell
    if (maze[x][y] == 1 || path[x][y] == 1) {
        return false;
    }
    
    // If we have reached the destination (bottom-right corner)
    if (x == HEIGHT - 1 && y == WIDTH - 1) {
        path[x][y] = 1; // Mark as part of the path
        return true;
    }
    
    // Mark the current cell as part of the path
    path[x][y] = 1;
    
    // Explore all directions
    for (int i = 0; i < 4; i++) {
        int newX = x + dir[i][0];
        int newY = y + dir[i][1];
        
        // Recur with the next cell
        if (findPath(newX, newY, path)) {
            return true;
        }
    }
    
    // Backtrack, unmark the path
    path[x][y] = 0;
    return false;
}

int main() {
    // Array to keep track of the path
    int path[HEIGHT][WIDTH] = {0};

    printf("Maze:\n");
    printMaze(maze, path);

    if (findPath(0, 0, path)) {
        printf("\nPath Found:\n");
        printMaze(maze, path);
    } else {
        printf("\nNo Path Found\n");
    }

    return 0;
}