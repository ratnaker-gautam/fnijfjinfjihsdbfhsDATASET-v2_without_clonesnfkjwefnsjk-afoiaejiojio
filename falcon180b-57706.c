//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// Function to generate random maze
void generateMaze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[0][0] = '.';
    maze[ROWS - 1][COLS - 1] = 'E';
}

// Function to print maze
void printMaze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to find route using depth-first search algorithm
void dfs(char maze[ROWS][COLS], int x, int y, char path[ROWS][COLS]) {
    int i, j;
    path[x][y] = '*';

    // Check if we have reached the end point
    if (x == COLS - 1 && y == ROWS - 1) {
        printf("Route found:\n");
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                printf("%c", path[i][j]);
            }
            printf("\n");
        }
        exit(0);
    }

    // Move up
    if (y > 0 && path[x][y - 1] == '.') {
        dfs(maze, x, y - 1, path);
    }

    // Move down
    if (y < ROWS - 1 && path[x][y + 1] == '.') {
        dfs(maze, x, y + 1, path);
    }

    // Move left
    if (x > 0 && path[x - 1][y] == '.') {
        dfs(maze, x - 1, y, path);
    }

    // Move right
    if (x < COLS - 1 && path[x + 1][y] == '.') {
        dfs(maze, x + 1, y, path);
    }
}

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    generateMaze(maze);
    char path[ROWS][COLS];
    dfs(maze, 0, 0, path);
    return 0;
}