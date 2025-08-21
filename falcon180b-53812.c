//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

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

// Function to generate random maze
void generateMaze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

// Function to find path using depth first search algorithm
void dfs(char maze[ROWS][COLS], int x, int y, int visited[ROWS][COLS]) {
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};
    int k;

    visited[x][y] = 1;

    for (k = 0; k < 4; k++) {
        int newX = x + dx[k];
        int newY = y + dy[k];

        if (newX >= 0 && newX < ROWS && newY >= 0 && newY < COLS && maze[newX][newY] == 1 && visited[newX][newY] == 0) {
            dfs(maze, newX, newY, visited);
        }
    }
}

// Function to solve maze and print solution
void solveMaze(char maze[ROWS][COLS], int startX, int startY) {
    int i, j;
    int visited[ROWS][COLS] = {0};
    int stackX[100], stackY[100];
    int top = -1;

    dfs(maze, startX, startY, visited);

    printf("Solution:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (visited[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    generateMaze(maze);
    printMaze(maze);
    solveMaze(maze, 0, 0);
    return 0;
}