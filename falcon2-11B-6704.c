//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    int rows;
    int cols;
    int maze[MAX_ROWS][MAX_COLS];
    int start_row;
    int start_col;
    int end_row;
    int end_col;
} Maze;

void print_maze(const Maze* maze);
int find_shortest_path(const Maze* maze, int start_row, int start_col, int end_row, int end_col);

int main() {
    Maze maze;
    maze.rows = 10;
    maze.cols = 10;

    maze.maze[0][0] = 1;
    maze.maze[1][0] = 0;
    maze.maze[2][0] = 0;
    maze.maze[3][0] = 0;
    maze.maze[4][0] = 1;
    maze.maze[5][0] = 1;
    maze.maze[6][0] = 1;
    maze.maze[7][0] = 0;
    maze.maze[8][0] = 0;
    maze.maze[9][0] = 0;

    maze.maze[0][1] = 1;
    maze.maze[1][1] = 0;
    maze.maze[2][1] = 0;
    maze.maze[3][1] = 0;
    maze.maze[4][1] = 0;
    maze.maze[5][1] = 0;
    maze.maze[6][1] = 0;
    maze.maze[7][1] = 0;
    maze.maze[8][1] = 1;
    maze.maze[9][1] = 0;

    maze.maze[0][2] = 1;
    maze.maze[1][2] = 0;
    maze.maze[2][2] = 1;
    maze.maze[3][2] = 1;
    maze.maze[4][2] = 1;
    maze.maze[5][2] = 0;
    maze.maze[6][2] = 0;
    maze.maze[7][2] = 0;
    maze.maze[8][2] = 0;
    maze.maze[9][2] = 0;

    maze.maze[0][3] = 1;
    maze.maze[1][3] = 1;
    maze.maze[2][3] = 1;
    maze.maze[3][3] = 1;
    maze.maze[4][3] = 1;
    maze.maze[5][3] = 1;
    maze.maze[6][3] = 1;
    maze.maze[7][3] = 1;
    maze.maze[8][3] = 0;
    maze.maze[9][3] = 0;

    maze.maze[0][4] = 1;
    maze.maze[1][4] = 1;
    maze.maze[2][4] = 1;
    maze.maze[3][4] = 1;
    maze.maze[4][4] = 1;
    maze.maze[5][4] = 1;
    maze.maze[6][4] = 1;
    maze.maze[7][4] = 0;
    maze.maze[8][4] = 0;
    maze.maze[9][4] = 0;

    maze.maze[0][5] = 1;
    maze.maze[1][5] = 1;
    maze.maze[2][5] = 1;
    maze.maze[3][5] = 1;
    maze.maze[4][5] = 1;
    maze.maze[5][5] = 1;
    maze.maze[6][5] = 1;
    maze.maze[7][5] = 1;
    maze.maze[8][5] = 1;
    maze.maze[9][5] = 0;

    maze.maze[0][6] = 1;
    maze.maze[1][6] = 1;
    maze.maze[2][6] = 1;
    maze.maze[3][6] = 1;
    maze.maze[4][6] = 1;
    maze.maze[5][6] = 1;
    maze.maze[6][6] = 1;
    maze.maze[7][6] = 1;
    maze.maze[8][6] = 1;
    maze.maze[9][6] = 0;

    maze.maze[0][7] = 1;
    maze.maze[1][7] = 1;
    maze.maze[2][7] = 1;
    maze.maze[3][7] = 1;
    maze.maze[4][7] = 1;
    maze.maze[5][7] = 1;
    maze.maze[6][7] = 1;
    maze.maze[7][7] = 1;
    maze.maze[8][7] = 1;
    maze.maze[9][7] = 0;

    maze.maze[0][8] = 1;
    maze.maze[1][8] = 1;
    maze.maze[2][8] = 1;
    maze.maze[3][8] = 1;
    maze.maze[4][8] = 1;
    maze.maze[5][8] = 1;
    maze.maze[6][8] = 1;
    maze.maze[7][8] = 1;
    maze.maze[8][8] = 1;
    maze.maze[9][8] = 0;

    maze.maze[0][9] = 1;
    maze.maze[1][9] = 1;
    maze.maze[2][9] = 1;
    maze.maze[3][9] = 1;
    maze.maze[4][9] = 1;
    maze.maze[5][9] = 1;
    maze.maze[6][9] = 1;
    maze.maze[7][9] = 1;
    maze.maze[8][9] = 1;
    maze.maze[9][9] = 0;

    maze.start_row = 0;
    maze.start_col = 0;
    maze.end_row = 8;
    maze.end_col = 8;

    printf("Maze: \n");
    print_maze(&maze);
    printf("Shortest path: %d\n", find_shortest_path(&maze, maze.start_row, maze.start_col, maze.end_row, maze.end_col));

    return 0;
}

void print_maze(const Maze* maze) {
    for (int i = 0; i < maze->rows; i++) {
        for (int j = 0; j < maze->cols; j++) {
            printf("%d ", maze->maze[i][j]);
        }
        printf("\n");
    }
}

int find_shortest_path(const Maze* maze, int start_row, int start_col, int end_row, int end_col) {
    int visited[MAX_ROWS][MAX_COLS];
    memset(visited, 0, sizeof(visited));

    int path[MAX_ROWS][MAX_COLS];
    memset(path, -1, sizeof(path));

    int* path_ptr = path + start_row * MAX_COLS + start_col;

    path[start_row][start_col] = start_row * MAX_COLS + start_col;

    if (start_row == end_row && start_col == end_col) {
        return 0;
    }

    if (start_row == end_row || start_col == end_col) {
        return -1;
    }

    for (int i = 0; i < maze->rows; i++) {
        for (int j = 0; j < maze->cols; j++) {
            if (maze->maze[i][j] == 1 &&!visited[i][j]) {
                int cost = 1;
                int row = i;
                int col = j;

                while (row!= start_row || col!= start_col) {
                    path_ptr--;
                    cost++;
                }

                path_ptr++;

                if (find_shortest_path(maze, row, col, end_row, end_col)!= -1) {
                    path[row][col] = path_ptr - 1;
                    visited[row][col] = 1;
                }
            }
        }
    }

    return path[end_row][end_col];
}