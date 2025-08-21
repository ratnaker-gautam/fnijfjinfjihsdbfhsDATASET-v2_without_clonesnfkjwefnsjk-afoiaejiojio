//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define MAZE_ROWS 10
#define MAZE_COLS 10

typedef struct {
    int x, y;
} Point;

void print_maze(int maze[MAZE_ROWS][MAZE_COLS]);
bool is_valid_move(int maze[MAZE_ROWS][MAZE_COLS], int x, int y);
bool dfs_maze_route_finder(int maze[MAZE_ROWS][MAZE_COLS], Point start, Point end, Point *path, size_t *path_size);

int main() {
    srand(time(NULL));

    int maze[MAZE_ROWS][MAZE_COLS];
    for (int i = 0; i < MAZE_ROWS; ++i) {
        for (int j = 0; j < MAZE_COLS; ++j) {
            maze[i][j] = rand() % 2;
        }
    }

    Point start = {2, 2}, end = {7, 7};
    Point path[MAZE_ROWS * MAZE_COLS];
    size_t path_size = 0;

    if (dfs_maze_route_finder(maze, start, end, path, &path_size)) {
        printf("Found a path!\n");
        print_maze(maze);
        printf("Path: ");
        for (size_t i = 0; i < path_size; ++i) {
            printf("(%d, %d) ", path[i].x, path[i].y);
        }
        printf("\n");
    } else {
        printf("Could not find a path.\n");
    }

    return 0;
}

void print_maze(int maze[MAZE_ROWS][MAZE_COLS]) {
    for (int i = 0; i < MAZE_ROWS; ++i) {
        for (int j = 0; j < MAZE_COLS; ++j) {
            printf(maze[i][j] ? " ██" : " ██ ");
        }
        printf("\n");
    }
}

bool is_valid_move(int maze[MAZE_ROWS][MAZE_COLS], int x, int y) {
    return x >= 0 && x < MAZE_ROWS && y >= 0 && y < MAZE_COLS && maze[x][y] != 1;
}

bool dfs_maze_route_finder(int maze[MAZE_ROWS][MAZE_COLS], Point start, Point end, Point *path, size_t *path_size) {
    if (start.x == end.x && start.y == end.y) {
        path[*path_size] = start;
        (*path_size)++;
        return true;
    }

    maze[start.x][start.y] = 1;

    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (!dx && !dy) continue;

            int next_x = start.x + dx, next_y = start.y + dy;
            if (!is_valid_move(maze, next_x, next_y)) continue;

            Point next = {next_x, next_y};
            if (dfs_maze_route_finder(maze, next, end, path, path_size)) {
                path[*path_size] = start;
                (*path_size)++;
                return true;
            }
        }
    }

    maze[start.x][start.y] = 0;
    return false;
}