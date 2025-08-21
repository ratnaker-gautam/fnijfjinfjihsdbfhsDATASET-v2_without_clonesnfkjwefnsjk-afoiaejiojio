//Falcon-180B DATASET v1.0 Category: Recursive ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Function to print the maze
void printMaze(char maze[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to generate a random maze
void generateMaze(char maze[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

// Function to solve the maze using recursive backtracking algorithm
void solveMaze(char maze[MAX_SIZE][MAX_SIZE], int x, int y) {
    int dir[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int nx, ny, k;

    maze[x][y] = 'S';

    for (k = 0; k < 4; k++) {
        nx = x + dir[k][0];
        ny = y + dir[k][1];

        if (nx >= 0 && nx < MAX_SIZE && ny >= 0 && ny < MAX_SIZE && maze[nx][ny] == '#') {
            maze[x][y] = '.';
            solveMaze(maze, nx, ny);
        }
    }
}

int main() {
    srand(time(NULL));

    char maze[MAX_SIZE][MAX_SIZE];
    generateMaze(maze);

    int startX, startY;
    do {
        startX = rand() % MAX_SIZE;
        startY = rand() % MAX_SIZE;
    } while (maze[startX][startY]!= '#');

    solveMaze(maze, startX, startY);

    printf("Generated Maze:\n");
    printMaze(maze);

    return 0;
}