//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 5
#define COL 5

// Structure to represent a cell in the grid
typedef struct {
    int x, y;
} Cell;

// A utility function to check if a given cell (x, y) is a valid cell
bool isValid(int row, int col, int x, int y) {
    return (x >= 0) && (x < row) && (y >= 0) && (y < col);
}

// A utility function to check if the destination cell is reached
bool isDestination(Cell cell, Cell dest) {
    return cell.x == dest.x && cell.y == dest.y;
}

// Function to print the path found
void printPath(Cell path[], int path_length) {
    printf("Path:\n");
    for (int i = 0; i < path_length; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

// Function to perform the DFS pathfinding algorithm
bool DFS(int grid[ROW][COL], Cell src, Cell dest, Cell path[], int *path_length) {
    // Check if we found a solution
    if (isDestination(src, dest)) {
        path[(*path_length)++] = src;
        return true;
    }

    // Check if the cell is valid and not blocked
    if (isValid(ROW, COL, src.x, src.y) && grid[src.x][src.y] == 0) {
        // Mark the cell as visited by blocking it
        grid[src.x][src.y] = 2;
        path[(*path_length)++] = src;

        // Explore neighbors (Up, Down, Left, Right)
        Cell next_moves[4] = {
            {src.x - 1, src.y}, // Up
            {src.x + 1, src.y}, // Down
            {src.x, src.y - 1}, // Left
            {src.x, src.y + 1}  // Right
        };

        for (int i = 0; i < 4; i++) {
            if (DFS(grid, next_moves[i], dest, path, path_length))
                return true;
        }

        // Backtrack: unmark the cell
        grid[src.x][src.y] = 0;
        (*path_length)--;
    }

    return false;
}

// Main function
int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0}
    };

    Cell src = {0, 0}; // Starting point
    Cell dest = {4, 4}; // Destination point
    Cell path[ROW * COL]; // Array to store the path
    int path_length = 0;

    if (DFS(grid, src, dest, path, &path_length)) {
        printf("Path found!\n");
        printPath(path, path_length);
    } else {
        printf("No path exists.\n");
    }

    return 0;
}