//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_MAZE_SIZE 100
#define INF INT_MAX

// Function to print the maze
void printMaze(int maze[MAX_MAZE_SIZE][MAX_MAZE_SIZE], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell is blocked or not
bool isBlocked(int maze[MAX_MAZE_SIZE][MAX_MAZE_SIZE], int x, int y) {
    return maze[x][y] == 0;
}

// Function to get the next valid cell to move to
int getNextCell(int maze[MAX_MAZE_SIZE][MAX_MAZE_SIZE], int x, int y, int size) {
    int nextX = x;
    int nextY = y;

    if (isBlocked(maze, x + 1, y) || isBlocked(maze, x - 1, y) || isBlocked(maze, x, y + 1) || isBlocked(maze, x, y - 1)) {
        nextX = x;
        nextY = y;
    } else if (isBlocked(maze, x + 1, y + 1) || isBlocked(maze, x - 1, y - 1)) {
        nextX = x;
        nextY = y;
    } else {
        nextX += (x == 0)? 1 : -1;
        nextY += (y == 0)? 1 : -1;
    }

    return nextX * size + nextY;
}

// Function to find the shortest path from start to end in the maze
void findShortestPath(int maze[MAX_MAZE_SIZE][MAX_MAZE_SIZE], int startX, int startY, int endX, int endY, int size, int *shortestPath) {
    // Base case: If start and end are the same, return 0
    if (startX == endX && startY == endY) {
        *shortestPath = 0;
        return;
    }

    // If start is blocked, return INF
    if (isBlocked(maze, startX, startY)) {
        *shortestPath = INF;
        return;
    }

    // If end is blocked, return INF
    if (isBlocked(maze, endX, endY)) {
        *shortestPath = INF;
        return;
    }

    // If start and end are not connected, return INF
    if (startX == endX && startY == endY + 1) {
        *shortestPath = INF;
        return;
    }

    int nextCell = getNextCell(maze, startX, startY, size);
    int nextPath = INF;

    // Recursively find the shortest path to the next cell
    findShortestPath(maze, startX, startY, nextCell, nextCell, size, &nextPath);

    // Update the shortest path if the next cell is the end cell
    if (nextCell == endX && nextCell == endY) {
        *shortestPath = nextPath;
        return;
    }

    // Recursively find the shortest path to the next cell
    findShortestPath(maze, nextCell, nextCell, endX, endY, size, shortestPath);
}

// Main function
int main() {
    int maze[MAX_MAZE_SIZE][MAX_MAZE_SIZE];
    int size = 10;
    int startX = 0;
    int startY = 0;
    int endX = 4;
    int endY = 4;
    int shortestPath = INF;

    // Initialize the maze with 1s for valid cells and 0s for blocked cells
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            maze[i][j] = 1;
        }
    }

    // Set the start and end cells to 0
    maze[startX][startY] = 0;
    maze[endX][endY] = 0;

    // Find the shortest path from start to end
    findShortestPath(maze, startX, startY, endX, endY, size, &shortestPath);

    // Print the shortest path
    printf("Shortest path from (%d, %d) to (%d, %d): %d\n", startX, startY, endX, endY, shortestPath);

    // Print the maze
    printMaze(maze, size);

    return 0;
}