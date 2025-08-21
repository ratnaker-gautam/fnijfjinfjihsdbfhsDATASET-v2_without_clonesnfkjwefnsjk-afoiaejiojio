//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 21
#define WALL 0
#define PATH 1
#define START 2
#define END 3

typedef struct {
    int x, y;
} Point;

Point start = {1, 1};
Point end = {WIDTH - 2, HEIGHT - 2};

int maze[WIDTH][HEIGHT];

void print_maze() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%c", (maze[x][y] == WALL) ? '#' : (maze[x][y] == PATH) ? ' ' : (maze[x][y] == START) ? 'S' : (maze[x][y] == END) ? 'E' : '-');
        }
        printf("\n");
    }
}

void randomize_maze(int x, int y, int visited) {
    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};
    int r;

    maze[x][y] = PATH;
    visited |= (1 << (x + y * WIDTH));

    for (r = 0; r < 4; r++) {
        int nx = x + dx[r], ny = y + dy[r];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT &&
            (maze[nx][ny] == WALL || (maze[nx][ny] == PATH && (visited & (1 << (nx + ny * WIDTH))) == 0))) {
            randomize_maze(nx, ny, visited | (1 << (x + y * WIDTH)));
        }
    }
}

int main() {
    srand(time(NULL));
    int visited = 0;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[x][y] = WALL;
        }
    }

    randomize_maze(start.x, start.y, visited);
    maze[start.x][start.y] = START;
    maze[end.x][end.y] = END;

    print_maze();

    return 0;
}