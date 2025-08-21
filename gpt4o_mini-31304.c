//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5 // Size of the maze
#define EMPTY 0 // Path
#define BLOCKED 1 // Wall
#define PATH 2 // Visited path

// Maze representation
int maze[N][N] = {
    {EMPTY, BLOCKED, EMPTY, BLOCKED, EMPTY},
    {EMPTY, BLOCKED, EMPTY, EMPTY, EMPTY},
    {BLOCKED, EMPTY, BLOCKED, BLOCKED, BLOCKED},
    {EMPTY, EMPTY, EMPTY, BLOCKED, EMPTY},
    {BLOCKED, BLOCKED, EMPTY, EMPTY, EMPTY}
};

// Directions for moving in the maze
int rowDir[] = {0, 1, 0, -1};
int colDir[] = {1, 0, -1, 0};

// Function to print the current maze state
void printMaze() {
    printf("Current Maze State:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == EMPTY) printf(" . ");
            else if (maze[i][j] == BLOCKED) printf(" # ");
            else if (maze[i][j] == PATH) printf(" * ");
        }
        printf("\n");
    }
}

// Function to check if the current position is within bounds and not blocked
bool isSafe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == EMPTY);
}

// Recursive function to find the path in the maze
bool findPath(int x, int y) {
    // If the current position is the bottom-right corner, return true
    if (x == N-1 && y == N-1) {
        maze[x][y] = PATH; // Mark the goal cell
        return true;
    }

    // Check if the cell is safe and unvisited
    if (isSafe(x, y)) {
        maze[x][y] = PATH; // Mark this cell as part of the path

        // Print the maze each time a cell is added to the path
        printMaze();

        // Explore all possible directions
        for (int dir = 0; dir < 4; dir++) {
            int newX = x + rowDir[dir];
            int newY = y + colDir[dir];

            if (findPath(newX, newY)) {
                return true;
            }
        }

        // Backtrack if no path is found
        maze[x][y] = EMPTY; // Unmark this cell
    }
    
    return false; // Return false if no path is found
}

// Main function
int main() {
    printf("Welcome to the Maze Route Finder!\n");
    printf("Find a path from the top-left corner to the bottom-right corner.\n");
    
    // Start at the top-left corner of the maze
    if (findPath(0, 0)) {
        printf("A path has been found!\n");
    } else {
        printf("No path exists from the start to the goal!\n");
    }
    
    return 0;
}