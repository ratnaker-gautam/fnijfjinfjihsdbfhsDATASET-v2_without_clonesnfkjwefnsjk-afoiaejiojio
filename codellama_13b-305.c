//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: accurate
/*
 * Maze Route Finder
 *
 * Given a maze represented as a 2D array, find a path from the starting point to the exit.
 * The maze is represented as a 2D array, where 0 represents a wall, 1 represents a path, and 2 represents the starting point.
 * The exit is represented by a 2 in the 2D array.
 *
 * Time complexity: O(n^2)
 * Space complexity: O(n^2)
 */

#include <stdio.h>
#include <stdlib.h>

#define N 10 // size of the maze

int maze[N][N] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

void print_maze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

void find_path(int maze[N][N], int start_x, int start_y, int end_x, int end_y) {
    int path[N][N];

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            path[i][j] = 0;
        }
    }

    path[start_x][start_y] = 1;

    int x = start_x;
    int y = start_y;

    while (x != end_x || y != end_y) {
        if (maze[x][y] == 1) {
            if (path[x + 1][y] == 0 && maze[x + 1][y] == 1) {
                path[x + 1][y] = 1;
                x++;
            } else if (path[x - 1][y] == 0 && maze[x - 1][y] == 1) {
                path[x - 1][y] = 1;
                x--;
            } else if (path[x][y + 1] == 0 && maze[x][y + 1] == 1) {
                path[x][y + 1] = 1;
                y++;
            } else if (path[x][y - 1] == 0 && maze[x][y - 1] == 1) {
                path[x][y - 1] = 1;
                y--;
            }
        }
    }

    print_maze(path);
}

int main() {
    int start_x = 0;
    int start_y = 0;
    int end_x = 0;
    int end_y = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 2) {
                start_x = i;
                start_y = j;
            } else if (maze[i][j] == 1) {
                end_x = i;
                end_y = j;
            }
        }
    }

    find_path(maze, start_x, start_y, end_x, end_y);

    return 0;
}