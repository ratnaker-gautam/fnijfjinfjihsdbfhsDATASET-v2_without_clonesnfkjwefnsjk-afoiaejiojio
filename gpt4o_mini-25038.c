//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX 10

// Directions for moving in the grid (right, down, left, up)
int rowDir[] = {0, 1, 0, -1};
int colDir[] = {1, 0, -1, 0};

// Structure to hold a cell's information in the grid
typedef struct {
    int x, y;
} Cell;

// A utility function to check if a cell is valid and walkable
bool isValid(int maze[MAX][MAX], int visited[MAX][MAX], int row, int col) {
    return (row >= 0 && row < MAX && col >= 0 && col < MAX && 
            maze[row][col] == 1 && !visited[row][col]);
}

// A function to perform Depth First Search (DFS) for pathfinding
bool DFS(int maze[MAX][MAX], int visited[MAX][MAX], Cell src, Cell dest, int pathLength) {
    // Base Case: If the destination is reached
    if (src.x == dest.x && src.y == dest.y) {
        printf("Path found with length: %d\n", pathLength);
        return true;
    }
    
    // Mark the current cell as visited
    visited[src.x][src.y] = true;

    // Explore all four possible directions
    for (int direction = 0; direction < 4; direction++) {
        int newX = src.x + rowDir[direction];
        int newY = src.y + colDir[direction];

        if (isValid(maze, visited, newX, newY)) {
            // Recursive Call
            if (DFS(maze, visited, (Cell){newX, newY}, dest, pathLength + 1)) {
                return true; // If path is found
            }
        }
    }

    // Backtrack: Unmark the current cell
    visited[src.x][src.y] = false;
    return false; // Path not found
}

// Initialize the maze and start the pathfinding
void pathfinding(int maze[MAX][MAX], Cell src, Cell dest) {
    // Initialize the visited array
    int visited[MAX][MAX] = { {0} }; 

    // Starting the DFS process
    if (!DFS(maze, visited, src, dest, 0)) {
        printf("No path exists from the source to the destination.\n");
    }
}

// Main function to demonstrate pathfinding
int main() {
    // An example maze (1 represents walkable paths, 0 represents walls)
    int maze[MAX][MAX] = {
        { 1, 0, 1, 1, 1, 0, 0, 0, 0, 0 },
        { 1, 0, 0, 0, 1, 1, 1, 0, 0, 0 },
        { 0, 0, 1, 0, 0, 0, 1, 0, 1, 0 },
        { 1, 0, 1, 1, 1, 0, 0, 0, 1, 1 },
        { 0, 0, 0, 0, 1, 1, 0, 1, 0, 0 },
        { 1, 1, 1, 0, 0, 0, 0, 1, 1, 1 },
        { 0, 0, 0, 0, 1, 1, 0, 0, 0, 1 },
        { 1, 1, 1, 1, 1, 0, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 1, 1, 1 },
        { 1, 1, 1, 1, 0, 0, 0, 0, 1, 1 },
    };

    // Define the source and destination points
    Cell src = {0, 0};
    Cell dest = {9, 9};

    // Call the pathfinding function
    printf("Finding path from (%d, %d) to (%d, %d)...\n", 
           src.x, src.y, dest.x, dest.y);
    pathfinding(maze, src, dest);

    return 0;
}