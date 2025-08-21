//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5 // Size of the maze
#define MAX_PATH 100 // Maximum length of the path

char maze[N][N] = {
    {'S', '.', '.', '#', '.'},
    {'#', '#', '.', '#', '.'},
    {'.', '.', '.', '#', '.'},
    {'.', '#', '#', '#', '.'},
    {'.', '.', '.', '.', 'E'}
};

int path[MAX_PATH][2];
int pathIndex = 0;

void printPath() {
    printf("Our love's journey through the maze:\n");
    for (int i = 0; i < pathIndex; i++) {
        printf("Step %d: (%d, %d)\n", i + 1, path[i][0], path[i][1]);
    }
}

bool isSafe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && (maze[x][y] == '.' || maze[x][y] == 'E'));
}

bool findPath(int x, int y) {
    // If we have reached the end
    if (maze[x][y] == 'E') {
        path[pathIndex][0] = x;
        path[pathIndex][1] = y;
        pathIndex++;
        return true;
    }

    // If the current cell is safe, mark it as part of the path
    if (isSafe(x, y)) {
        path[pathIndex][0] = x;
        path[pathIndex][1] = y;
        pathIndex++;

        // Move right
        if (findPath(x, y + 1)) {
            return true;
        }

        // Move down
        if (findPath(x + 1, y)) {
            return true;
        }

        // Move left
        if (findPath(x, y - 1)) {
            return true;
        }

        // Move up
        if (findPath(x - 1, y)) {
            return true;
        }

        // Backtrack if no path is found
        pathIndex--;
    }

    return false;
}

int main() {
    printf("In a world of tangled paths and endless turns,\n");
    printf("I embark on a quest to find my way to you, my love,\n");
    printf("With each step, I hope the light will guide me through.\n");

    if (findPath(0, 0)) {
        printf("At long last, I've found a way!\n");
        printPath();
        printf("Our love shall conquer the maze until eternity!\n");
    } else {
        printf("Alas, my love, the path remains hidden...\n");
    }

    return 0;
}