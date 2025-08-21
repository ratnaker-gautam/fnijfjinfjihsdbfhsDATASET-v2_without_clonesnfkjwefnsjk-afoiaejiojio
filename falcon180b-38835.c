//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define ROBOT_SIZE 3
#define EMPTY''
#define ROBOT 'R'
#define WALL '#'
#define PATH '.'

void init_maze(char maze[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            maze[i][j] = WALL;
        }
    }
}

void create_path(char maze[SIZE][SIZE]) {
    int i, j, k;
    srand(time(NULL));
    for (i = 0; i < 50; i++) {
        j = rand() % SIZE;
        k = rand() % SIZE;
        while (maze[j][k]!= WALL) {
            j = rand() % SIZE;
            k = rand() % SIZE;
        }
        maze[j][k] = PATH;
    }
}

void place_robot(char maze[SIZE][SIZE], int x, int y) {
    int i, j;
    for (i = 0; i < ROBOT_SIZE; i++) {
        for (j = 0; j < ROBOT_SIZE; j++) {
            maze[x + i][y + j] = ROBOT;
        }
    }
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

int main() {
    char maze[SIZE][SIZE];
    init_maze(maze);
    create_path(maze);
    place_robot(maze, 0, 0);
    print_maze(maze);
    return 0;
}