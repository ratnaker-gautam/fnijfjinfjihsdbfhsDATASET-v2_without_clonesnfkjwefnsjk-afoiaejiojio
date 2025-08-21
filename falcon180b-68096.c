//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Function to generate a random maze
void generateMaze(char maze[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

// Function to print the maze
void printMaze(char maze[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (maze[i][j] == 0) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

// Function to find a path through the maze using depth-first search
int dfs(char maze[SIZE][SIZE], int x, int y, int dx, int dy) {
    int nx, ny, cnt = 0;
    maze[x][y] = 1;

    if (x == dx && y == dy) {
        return 1;
    }

    if (x + dx >= SIZE || x + dx < 0 || y + dy >= SIZE || y + dy < 0) {
        return 0;
    }

    if (maze[x + dx][y + dy] == 0) {
        nx = x + dx;
        ny = y + dy;
        cnt += dfs(maze, x, y, nx, ny);
    }

    if (cnt > 0) {
        return cnt;
    }

    return 0;
}

// Function to solve the maze
void solveMaze(char maze[SIZE][SIZE]) {
    int i, j, x, y, cnt = 0;
    int startX, startY, endX, endY;

    srand(time(NULL));
    generateMaze(maze);

    startX = rand() % SIZE;
    startY = rand() % SIZE;
    endX = rand() % SIZE;
    endY = rand() % SIZE;

    while (cnt == 0) {
        cnt = dfs(maze, startX, startY, endX, endY);
    }

    printMaze(maze);
}

int main() {
    char maze[SIZE][SIZE];
    solveMaze(maze);
    return 0;
}