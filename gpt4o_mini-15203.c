//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 10
#define COL 10

// Define a structure for a cell in the maze
typedef struct {
    int x, y;
} Cell;

// Create a maze representation
int maze[ROW][COL] = {
    { 1, 0, 1, 1, 1, 0, 1, 0, 1, 1 },
    { 1, 0, 1, 0, 0, 0, 1, 0, 1, 1 },
    { 1, 0, 1, 1, 1, 1, 1, 0, 1, 1 },
    { 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 },
    { 1, 1, 1, 0, 1, 1, 1, 1, 1, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 0, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

// Declare pathfinding variables
bool visited[ROW][COL] = { false };

// Function declaration
bool findPath(int x, int y, Cell path[], int step);

int main() {
    Cell path[ROW * COL];
    int startX = 0, startY = 0; // Starting point
    int endX = ROW - 1, endY = COL - 1; // Ending point

    printf("Maze Pathfinding Algorithm in a Puzzling Style!\n");
    printf("Start at (%d, %d) and find a way to (%d, %d)\n\n", startX, startY, endX, endY);

    if (findPath(startX, startY, path, 0)) {
        printf("Path found:\n");
        for (int i = 0; path[i].x != endX || path[i].y != endY; i++) {
            printf(" -> (%d, %d)", path[i].x, path[i].y);
        }
        printf(" -> (%d, %d)\n", endX, endY);
    } else {
        printf("No path found!\n");
    }

    return 0;
}

bool findPath(int x, int y, Cell path[], int step) {
    // Check if out of bounds
    if (x < 0 || x >= ROW || y < 0 || y >= COL || maze[x][y] == 0 || visited[x][y]) {
        return false;
    }

    // If you reached the end
    if (x == ROW - 1 && y == COL - 1) {
        path[step].x = x;
        path[step].y = y;
        return true;
    }

    // Mark cell as visited
    visited[x][y] = true;
    path[step].x = x;
    path[step].y = y;

    // Explore all four directions
    if (findPath(x + 1, y, path, step + 1) || // Down
        findPath(x, y + 1, path, step + 1) || // Right
        findPath(x - 1, y, path, step + 1) || // Up
        findPath(x, y - 1, path, step + 1)) { // Left
        return true;
    }

    // If none of the paths work out, backtrack
    visited[x][y] = false;
    return false;
}