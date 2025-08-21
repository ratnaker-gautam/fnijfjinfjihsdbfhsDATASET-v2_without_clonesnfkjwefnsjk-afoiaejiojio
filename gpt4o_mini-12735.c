//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 9
#define COL 10

// A utility function to print the constructed distance array
void printPath(int path[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", path[i][j]);
        }
        printf("\n");
    }
}

// A utility function to check whether the given cell (row, col)
// can be included in the path
bool isSafe(int maze[ROW][COL], int visited[ROW][COL], int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && 
            maze[row][col] == 1 && !visited[row][col]);
}

// A utility function to solve the Maze problem using Backtracking
bool solveMazeUtil(int maze[ROW][COL], int visited[ROW][COL], int path[ROW][COL], 
                   int x, int y, int destX, int destY) {
    // If (x, y) is the destination, return true
    if (x == destX && y == destY) {
        path[x][y] = 1;
        return true;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, visited, x, y)) {
        // Mark x, y as part of the solution path
        visited[x][y] = true;
        path[x][y] = 1;

        // Move forward in the x direction
        if (solveMazeUtil(maze, visited, path, x + 1, y, destX, destY))
            return true;

        // If moving in the x direction doesn't give solution then
        // Move down in the y direction
        if (solveMazeUtil(maze, visited, path, x, y + 1, destX, destY))
            return true;

        // If moving in the y direction doesn't give solution then
        // Move backwards in the x direction
        if (solveMazeUtil(maze, visited, path, x - 1, y, destX, destY))
            return true;

        // If moving backwards in the x direction doesn't give solution 
        // then Move upwards in the y direction
        if (solveMazeUtil(maze, visited, path, x, y - 1, destX, destY))
            return true;

        // backtrack
        path[x][y] = 0;
        return false;
    }

    return false;
}

// This function solves the Maze problem using Backtracking
bool solveMaze(int maze[ROW][COL], int startX, int startY, int destX, int destY) {
    int visited[ROW][COL] = { {0} };
    int path[ROW][COL] = { {0} };

    if (solveMazeUtil(maze, visited, path, startX, startY, destX, destY) == false) {
        printf("Solution doesn't exist\n");
        return false;
    }

    printPath(path);
    return true;
}

int main() {
    int maze[ROW][COL] = {
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 1, 0, 1, 1, 0, 1, 1, 1, 0 },
        { 0, 1, 0, 0, 1, 0, 0, 0, 1, 0 },
        { 0, 1, 0, 1, 1, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 1, 1, 1, 0 },
        { 0, 1, 1, 1, 1, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 1, 1, 1, 1, 0, 0 },
        { 0, 1, 0, 0, 0, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 1, 0, 0, 0, 1, 1 }
    };

    int startX = 0, startY = 0; // Starting point
    int destX = 8, destY = 9;    // Destination point

    solveMaze(maze, startX, startY, destX, destY);

    return 0;
}