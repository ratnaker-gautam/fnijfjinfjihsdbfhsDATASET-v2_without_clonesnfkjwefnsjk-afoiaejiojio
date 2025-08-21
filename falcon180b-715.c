//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define WALL '#'
#define PATH''
#define START 'S'
#define END 'E'
#define VISITED '.'

void createMaze(char maze[SIZE][SIZE]);
void printMaze(const char maze[SIZE][SIZE]);
int isValid(int x, int y);
void dfs(char maze[SIZE][SIZE], int x, int y);

int main() {
    srand(time(NULL));

    char maze[SIZE][SIZE];
    createMaze(maze);

    printMaze(maze);

    return 0;
}

void createMaze(char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            maze[i][j] = WALL;
        }
    }

    dfs(maze, 0, 0);

    maze[0][0] = START;
    maze[SIZE - 1][SIZE - 1] = END;
}

void printMaze(const char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int isValid(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

void dfs(char maze[SIZE][SIZE], int x, int y) {
    int directions[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    int count = 0;

    while (count < 4) {
        int dx = directions[count][0];
        int dy = directions[count][1];

        int nx = x + dx;
        int ny = y + dy;

        if (isValid(nx, ny) && maze[nx][ny] == WALL) {
            maze[x][y] |= (1 << count);
            maze[nx][ny] &= ~(1 << count);

            dfs(maze, nx, ny);

            ++count;
        } else {
            ++count;
        }
    }
}