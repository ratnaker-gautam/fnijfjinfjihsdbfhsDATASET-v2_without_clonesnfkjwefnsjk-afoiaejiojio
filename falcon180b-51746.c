//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define START_X 0
#define START_Y 0
#define END_X 19
#define END_Y 9
#define WALL '#'
#define PATH '.'
#define VISITED '*'

void generate_maze(char maze[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }
    maze[0][0] = PATH;
    maze[HEIGHT - 1][WIDTH - 1] = PATH;
    int dir = rand() % 4;
    dfs(maze, START_X, START_Y, dir);
}

void dfs(char maze[HEIGHT][WIDTH], int x, int y, int dir) {
    maze[y][x] = VISITED;
    int nx, ny;
    switch (dir) {
        case 0:
            ny = y - 1;
            break;
        case 1:
            nx = x + 1;
            ny = y;
            break;
        case 2:
            nx = x;
            ny = y + 1;
            break;
        case 3:
            nx = x - 1;
            ny = y;
            break;
    }
    if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == WALL) {
        maze[ny][nx] = PATH;
        dfs(maze, nx, ny, rand() % 4);
    }
}

void print_maze(const char maze[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];
    generate_maze(maze);
    print_maze(maze);
    return 0;
}