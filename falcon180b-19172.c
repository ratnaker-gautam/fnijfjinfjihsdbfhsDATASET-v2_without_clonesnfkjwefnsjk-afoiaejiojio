//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random maze
void generateMaze(char maze[10][10]) {
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            maze[i][j] = rand() % 2? 'X' : '.';
        }
    }
    // Set start and end points
    maze[0][0] = '.';
    maze[9][9] = 'E';
}

// Function to print the maze
void printMaze(char maze[10][10]) {
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to find the path from start to end using depth-first search
void dfs(char maze[10][10], int x, int y) {
    int i, j;
    maze[y][x] = '.';
    if (y == 9 && x == 9) {
        printf("Path found!\n");
        return;
    }
    if (y >= 0 && y < 10 && x >= 0 && x < 10 && maze[y][x] == '.') {
        dfs(maze, x, y);
    }
    if (y >= 0 && y < 10 && x >= 0 && x < 10 && maze[y][x] == '.') {
        dfs(maze, x, y);
    }
    if (y >= 0 && y < 10 && x >= 0 && x < 10 && maze[y][x] == '.') {
        dfs(maze, x, y);
    }
    if (y >= 0 && y < 10 && x >= 0 && x < 10 && maze[y][x] == '.') {
        dfs(maze, x, y);
    }
}

int main() {
    srand(time(NULL));
    char maze[10][10];
    generateMaze(maze);
    printMaze(maze);
    dfs(maze, 0, 0);
    return 0;
}