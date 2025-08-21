//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define WALL 'X'
#define PATH 'O'
#define START 'S'
#define END 'E'
#define VISITED 'V'

void generateMaze(char maze[SIZE][SIZE]);
void printMaze(const char maze[SIZE][SIZE]);
void solveMaze(char maze[SIZE][SIZE]);

int main() {
    srand(time(NULL));
    char maze[SIZE][SIZE];
    generateMaze(maze);
    printMaze(maze);
    solveMaze(maze);
    return 0;
}

void generateMaze(char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            maze[i][j] = WALL;
        }
    }
    maze[0][0] = START;
    maze[SIZE - 1][SIZE - 1] = END;
}

void printMaze(const char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void solveMaze(char maze[SIZE][SIZE]) {
    int startI = 0, startJ = 0;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (maze[i][j] == START) {
                startI = i;
                startJ = j;
                break;
            }
        }
    }
    dfs(maze, startI, startJ);
}

void dfs(char maze[SIZE][SIZE], int i, int j) {
    if (i < 0 || i >= SIZE || j < 0 || j >= SIZE || maze[i][j] == WALL)
        return;
    if (maze[i][j] == END) {
        printf("Solution:\n");
        while (i >= 0 && j >= 0 && maze[i][j]!= WALL) {
            printf("(%d,%d) ", i, j);
            i--;
            j--;
        }
        printf("\n");
        return;
    }
    maze[i][j] = VISITED;
    dfs(maze, i - 1, j);
    dfs(maze, i + 1, j);
    dfs(maze, i, j - 1);
    dfs(maze, i, j + 1);
}