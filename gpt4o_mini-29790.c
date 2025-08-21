//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 5
#define COL 5

// A structure to represent a cell in the grid
typedef struct {
    int x, y;
} Cell;

// Directions for moving up, down, left, right
int rowDirection[] = {-1, 1, 0, 0};
int colDirection[] = {0, 0, -1, 1};

// Function prototypes
bool isValid(int maze[ROW][COL], int visited[ROW][COL], int x, int y);
bool findPath(int maze[ROW][COL], int visited[ROW][COL], int x, int y, Cell path[], int stepIndex);
void printPath(Cell path[], int stepCount);

// Main function
int main() {
    // Define a simple maze (1 = path, 0 = wall)
    int maze[ROW][COL] = {
        {1, 0, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 0, 1},
        {0, 0, 0, 1, 1},
        {1, 1, 1, 1, 1}
    };

    int visited[ROW][COL] = { {0} }; // Keeps track of visited cells
    Cell path[ROW * COL]; // To store the path taken
    int stepCount = 0; // Counter for the path length

    if (findPath(maze, visited, 0, 0, path, stepCount)) { // Start from the top-left corner
        printf("The path from the start to the goal is:\n");
        printPath(path, stepCount);
    } else {
        printf("No path found from start to goal.\n");
    }

    return 0;
}

// Function to check if a cell can be part of the solution
bool isValid(int maze[ROW][COL], int visited[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && maze[x][y] && !visited[x][y]);
}

// Recursive utility to find the path from the source to destination
bool findPath(int maze[ROW][COL], int visited[ROW][COL], int x, int y, Cell path[], int stepIndex) {
    // If we reach the bottom-right corner, return true
    if (x == ROW - 1 && y == COL - 1) {
        path[stepIndex].x = x;
        path[stepIndex].y = y;
        return true;
    }

    // Check if the cell is valid
    if (isValid(maze, visited, x, y)) {
        // Mark the cell as visited
        visited[x][y] = 1;
        path[stepIndex].x = x;
        path[stepIndex].y = y;

        // Move in all four directions
        for (int i = 0; i < 4; i++) {
            if (findPath(maze, visited, x + rowDirection[i], y + colDirection[i], path, stepIndex + 1)) {
                return true;
            }
        }

        // If no move worked out, unmark this cell as part of the solution path
        visited[x][y] = 0;
    }

    return false; // Backtrack
}

// Function to print the path
void printPath(Cell path[], int stepCount) {
    for (int i = 0; i <= stepCount; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}