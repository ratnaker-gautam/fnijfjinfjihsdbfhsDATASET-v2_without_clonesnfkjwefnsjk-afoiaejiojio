//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 5

int maze[MAZE_SIZE][MAZE_SIZE] = {
    { 1, 0, 1, 1, 1 },
    { 1, 0, 1, 0, 1 },
    { 1, 1, 1, 0, 1 },
    { 0, 0, 0, 0, 1 },
    { 1, 1, 1, 0, 1 }
};

int solution[MAZE_SIZE][MAZE_SIZE] = { { 0 } };

void printSolution() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf(" %d ", solution[i][j]);
        }
        printf("\n");
    }
}

int isSafe(int x, int y) {
    return (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && maze[x][y] == 1);
}

int findPath(int x, int y) {
    if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
        solution[x][y] = 1;
        return 1; // Exit found
    }

    if (isSafe(x, y)) {
        solution[x][y] = 1; // Mark as part of solution

        // Move right
        if (findPath(x, y + 1)) {
            return 1;
        }

        // Move down
        if (findPath(x + 1, y)) {
            return 1;
        }

        // Move left
        if (findPath(x, y - 1)) {
            return 1;
        }

        // Move up
        if (findPath(x - 1, y)) {
            return 1;
        }

        // Backtrack
        solution[x][y] = 0;
        return 0; // No solution found
    }

    return 0; // Not safe to proceed
}

int main() {
    if (findPath(0, 0)) {
        printf("Found a path through the maze:\n");
        printSolution();
    } else {
        printf("No path exists in the maze!\n");
    }
    return 0;
}