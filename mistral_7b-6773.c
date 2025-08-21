//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11
#define START_X 1
#define START_Y 1
#define END_X WIDTH - 2
#define END_Y HEIGHT - 2

char maze[HEIGHT][WIDTH];

bool is_valid_move(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[y][x] != '#';
}

void print_maze() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j)
            printf("%c", maze[i][j]);
        printf("\n");
    }
}

void find_path(int x, int y, int *path_x, int *path_y, int *path_len) {
    maze[y][x] = '.' ;
    path_x[*path_len] = x;
    path_y[*path_len] = y;
    ++*path_len;

    if (x == END_X && y == END_Y) {
        return;
    }

    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (!dx && !dy)
                continue;

            int next_x = x + dx, next_y = y + dy;
            if (is_valid_move(next_x, next_y)) {
                find_path(next_x, next_y, path_x, path_y, path_len);
                return;
            }
        }
    }

    maze[y][x] = maze[y][x] == '.' ? '*' : maze[y][x];
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; ++i)
        for (int j = 0; j < WIDTH; ++j)
            maze[i][j] = rand() % 2 == 0 ? '#' : ' ';

    maze[START_Y][START_X] = 'S';
    maze[END_Y][END_X] = 'E';

    int path_x[WIDTH * HEIGHT], path_y[WIDTH * HEIGHT], path_len = 0;
    find_path(START_X, START_Y, path_x, path_y, &path_len);

    printf("Solution:\n");
    for (int i = 0; i < path_len; ++i) {
        printf("(%d, %d) ", path_x[i], path_y[i]);
    }
    printf("\n");

    print_maze();

    return 0;
}