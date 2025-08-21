//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: puzzling
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <limits.h>

// Puzzle: Find the path from the start to the end in a maze.

// The maze is represented as a 2D array of characters.
// The start is represented by 'S'.
// The end is represented by 'E'.
// The walls are represented by 'X'.
// The empty spaces are represented by '.'.

// The path is represented as a sequence of characters.
// The path can only move in the four cardinal directions (up, down, left, right).
// The path cannot move through walls.

// Example maze:
//
// S....
// .X...
// .X.E.
// .....
//
// The path from the start to the end is:
//
// S-E

char maze[5][5] = {
    {'S', '.', '.', '.', '.'},
    {'.', 'X', '.', '.', '.'},
    {'.', 'X', 'E', '.', '.'},
    {'.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.'},
};

int path[5][5];

// Find the path from the start to the end in the maze.
int find_path(int x, int y) {
    // Check if the current position is the end.
    if (maze[x][y] == 'E') {
        return 1;
    }

    // Check if the current position is a wall.
    if (maze[x][y] == 'X') {
        return 0;
    }

    // Check if the current position has already been visited.
    if (path[x][y] != 0) {
        return path[x][y];
    }

    // Mark the current position as visited.
    path[x][y] = 1;

    // Try moving up.
    if (x > 0 && find_path(x - 1, y)) {
        return 1;
    }

    // Try moving down.
    if (x < 4 && find_path(x + 1, y)) {
        return 1;
    }

    // Try moving left.
    if (y > 0 && find_path(x, y - 1)) {
        return 1;
    }

    // Try moving right.
    if (y < 4 && find_path(x, y + 1)) {
        return 1;
    }

    // No path found.
    return 0;
}

int main() {
    // Find the path from the start to the end in the maze.
    int found = find_path(0, 0);

    // Print the path.
    if (found) {
        for (int x = 0; x < 5; x++) {
            for (int y = 0; y < 5; y++) {
                if (path[x][y] != 0) {
                    printf("%c", maze[x][y]);
                }
            }
        }
    } else {
        printf("No path found.\n");
    }

    return 0;
}