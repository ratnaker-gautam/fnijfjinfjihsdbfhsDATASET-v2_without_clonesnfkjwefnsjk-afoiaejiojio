//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    int row;
    int col;
} coord_t;

typedef struct {
    coord_t start;
    coord_t end;
} maze_t;

coord_t find_maze_route(maze_t maze, int *visited, int num_rows, int num_cols, int start_row, int start_col) {
    int rows = maze.start.row;
    int cols = maze.start.col;

    visited[rows * num_cols + cols] = 1;

    while (rows >= 0 && rows < num_rows && cols >= 0 && cols < num_cols) {
        int neighbors[4] = {rows - 1, rows + 1, cols - 1, cols + 1};

        for (int i = 0; i < 4; i++) {
            if (neighbors[i] < 0 || neighbors[i] >= num_rows || neighbors[i] < 0 || neighbors[i] >= num_cols) {
                continue;
            }

            if (visited[neighbors[i] * num_cols + cols] == 0) {
                visited[neighbors[i] * num_cols + cols] = 1;

                if (neighbors[i] * num_cols + cols == maze.end.row * num_cols + maze.end.col) {
                    return maze.end;
                }
            }
        }

        rows--;
        cols--;
    }

    return maze.start;
}

int main() {
    int num_rows = 5;
    int num_cols = 5;
    int start_row = 2;
    int start_col = 2;
    int end_row = 4;
    int end_col = 4;

    maze_t maze = {
        {start_row, start_col},
        {end_row, end_col}
    };

    int visited[num_rows * num_cols];
    memset(visited, 0, sizeof(visited));

    coord_t route = find_maze_route(maze, visited, num_rows, num_cols, start_row, start_col);

    printf("Route: %d, %d\n", route.row, route.col);

    return 0;
}