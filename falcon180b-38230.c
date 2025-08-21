//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define EMPTY '.'
#define WALL '#'
#define ROBOT 'R'
#define GOAL 'G'

void generate_maze(char maze[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            maze[i][j] = WALL;
        }
    }
    maze[0][0] = ROBOT;
    maze[SIZE - 1][SIZE - 1] = GOAL;
}

void print_maze(char maze[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void move_robot(char maze[SIZE][SIZE], int x, int y, int dx, int dy) {
    int nx, ny;
    if (dx == 0 && dy == 0) {
        return;
    }
    nx = x + dx;
    ny = y + dy;
    if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && maze[nx][ny]!= WALL) {
        maze[x][y] = EMPTY;
        maze[nx][ny] = ROBOT;
        x = nx;
        y = ny;
    }
}

int main() {
    srand(time(NULL));
    char maze[SIZE][SIZE];
    generate_maze(maze);
    print_maze(maze);
    int x = 0, y = 0;
    while (x!= SIZE - 1 || y!= SIZE - 1) {
        int dir = rand() % 4;
        move_robot(maze, x, y, 0, 1);
        move_robot(maze, x, y, 1, 0);
        move_robot(maze, x, y, 0, -1);
        move_robot(maze, x, y, -1, 0);
    }
    print_maze(maze);
    return 0;
}