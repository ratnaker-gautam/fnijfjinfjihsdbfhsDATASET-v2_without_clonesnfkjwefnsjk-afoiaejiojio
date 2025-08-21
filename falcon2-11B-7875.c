//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_ROWS 10
#define MAX_COLS 10

// Function to print the maze
void printMaze(int maze[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%c", '.');
        }
        printf("\n");
    }
}

// Function to check if a cell is blocked
bool isBlocked(int maze[MAX_ROWS][MAX_COLS], int x, int y) {
    return maze[x][y] == 'X';
}

// Function to check if a cell is the exit
bool isExit(int maze[MAX_ROWS][MAX_COLS], int x, int y) {
    return maze[x][y] == 'E';
}

// Function to check if a cell is a wall
bool isWall(int maze[MAX_ROWS][MAX_COLS], int x, int y) {
    return maze[x][y] == 'W';
}

// Function to check if a cell is a path
bool isPath(int maze[MAX_ROWS][MAX_COLS], int x, int y) {
    return maze[x][y] == '.';
}

// Function to find the path from the start to the exit
void findMazeRoute(int maze[MAX_ROWS][MAX_COLS], int startX, int startY, int endX, int endY) {
    int x = startX;
    int y = startY;

    // Mark the start cell as visited
    maze[x][y] = 'V';

    bool found = false;
    while (!found) {
        // Check if the current cell is the exit
        if (isExit(maze, x, y)) {
            found = true;
        } else if (isWall(maze, x, y)) {
            x++;
        } else if (isWall(maze, x, y) &&!isBlocked(maze, x + 1, y)) {
            x++;
        } else if (isWall(maze, x, y) &&!isBlocked(maze, x - 1, y)) {
            x--;
        } else if (isWall(maze, x, y) &&!isBlocked(maze, x, y + 1)) {
            y++;
        } else if (isWall(maze, x, y) &&!isBlocked(maze, x, y - 1)) {
            y--;
        } else {
            printf("No path found\n");
            break;
        }
    }

    // Backtrack to find the path
    int pathX[MAX_ROWS];
    int pathY[MAX_COLS];
    int pathLength = 0;

    while (x!= endX || y!= endY) {
        pathX[pathLength] = x;
        pathY[pathLength] = y;
        pathLength++;

        if (x > endX) {
            x--;
        } else if (x < endX) {
            x++;
        } else if (y > endY) {
            y--;
        } else if (y < endY) {
            y++;
        }
    }

    // Print the path
    printf("Path from (%d, %d) to (%d, %d):\n", startX, startY, endX, endY);
    printf("  ");
    for (int i = pathLength - 1; i >= 0; i--) {
        printf("%d ", pathX[i]);
    }
    printf("\n");
    printf("  ");
    for (int i = pathLength - 1; i >= 0; i--) {
        printf("%d ", pathY[i]);
    }
    printf("\n");
}

int main() {
    int maze[MAX_ROWS][MAX_COLS] = {
        {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
        {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
        {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
        {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
        {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
        {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
        {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
        {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
        {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
        {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
    };
    int startX = 4;
    int startY = 4;
    int endX = 9;
    int endY = 9;

    findMazeRoute(maze, startX, startY, endX, endY);

    return 0;
}