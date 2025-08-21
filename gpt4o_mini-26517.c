//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 9
#define COL 10

// A structure to hold the coordinates of a cell
typedef struct Cell {
    int x, y;
} Cell;

// A utility function to check if the cell is valid
bool isValid(int maze[ROW][COL], int visited[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && maze[x][y] == 1 && !visited[x][y]);
}

// A utility function to print the path
void printPath(Cell path[], int pathIndex) {
    printf("Path from source to destination:\n");
    for (int i = 0; i <= pathIndex; i++) {
        printf("(%d, %d)", path[i].x, path[i].y);
        if (i < pathIndex) {
            printf(" -> ");
        }
    }
    printf("\n");
}

// Recursive function to solve the maze using Backtracking
bool solveMazeUtil(int maze[ROW][COL], int visited[ROW][COL], int x, int y, Cell path[], int *pathIndex) {
    // If we reach the bottom-right corner, return true
    if (x == ROW - 1 && y == COL - 1) {
        path[*pathIndex].x = x;
        path[*pathIndex].y = y;
        (*pathIndex)++;
        return true;
    }

    // Check if it is safe to move to this cell
    if (isValid(maze, visited, x, y)) {
        visited[x][y] = true;
        path[*pathIndex].x = x;
        path[*pathIndex].y = y;
        (*pathIndex)++;

        // Move forward in the x direction
        if (solveMazeUtil(maze, visited, x + 1, y, path, pathIndex)) {
            return true;
        }

        // If moving in the x direction doesn't lead to a solution,
        // Move down in the y direction
        if (solveMazeUtil(maze, visited, x, y + 1, path, pathIndex)) {
            return true;
        }

        // If neither forward nor down works, backtrack
        (*pathIndex)--;
        visited[x][y] = false;
        return false;
    }

    return false;
}

// Function to solve the maze
void solveMaze(int maze[ROW][COL]) {
    int visited[ROW][COL] = { { false } };
    Cell path[ROW * COL]; // To store the path
    int pathIndex = 0;

    if (!solveMazeUtil(maze, visited, 0, 0, path, &pathIndex)) {
        printf("No path found.\n");
        return;
    }

    printPath(path, pathIndex - 1);
}

int main() {
    // A sample maze
    int maze[ROW][COL] = {
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 1, 0, 1, 1, 1, 1, 0, 1, 0 },
        { 0, 1, 0, 0, 0, 0, 1, 1, 1, 0 },
        { 0, 1, 1, 1, 0, 0, 0, 0, 1, 0 },
        { 0, 0, 0, 1, 1, 1, 0, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 1, 1, 0 },
        { 0, 0, 1, 1, 1, 1, 1, 1, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 1, 1, 0 },
        { 1, 1, 1, 1, 0, 0, 0, 0, 0, 1 }
    };

    solveMaze(maze);
    return 0;
}