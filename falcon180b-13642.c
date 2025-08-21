//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 21 // size of the maze
#define WALL '#' // symbol for walls
#define PATH'' // symbol for paths

void generateMaze(char maze[SIZE][SIZE], int x, int y);
void printMaze(const char maze[SIZE][SIZE]);

int main() {
    srand(time(NULL)); // seed random number generator with current time

    char maze[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            maze[i][j] = WALL;
        }
    }

    generateMaze(maze, 0, 0);
    printMaze(maze);

    return 0;
}

void generateMaze(char maze[SIZE][SIZE], int x, int y) {
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int numDirections = rand() % 4;

    for (int i = 0; i < numDirections; i++) {
        int dx = directions[i][0];
        int dy = directions[i][1];

        int nx = x + dx;
        int ny = y + dy;

        if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && maze[nx][ny] == WALL) {
            maze[x][y] |= (1 << i);
            generateMaze(maze, nx, ny);
        }
    }
}

void printMaze(const char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}