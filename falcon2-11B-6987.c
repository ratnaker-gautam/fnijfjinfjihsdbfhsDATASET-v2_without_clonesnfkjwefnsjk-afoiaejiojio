//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_STEPS 1000

int maze[MAX_ROWS][MAX_COLS];
int visited[MAX_ROWS][MAX_COLS];
int start_row, start_col;
int end_row, end_col;
int steps;

void print_maze(int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (visited[i][j]) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void clear_maze() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            visited[i][j] = 0;
            maze[i][j] = 0;
        }
    }
}

void fill_maze() {
    srand(time(NULL));

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            maze[i][j] = rand() % 2;
            if (maze[i][j] == 0) {
                maze[i][j] = 1;
            } else {
                maze[i][j] = 0;
            }
        }
    }
}

void dfs(int row, int col) {
    visited[row][col] = 1;
    steps++;

    int n_rows = MAX_ROWS;
    int n_cols = MAX_COLS;

    if (row > 0) {
        if (!visited[row - 1][col] && maze[row - 1][col] == 0) {
            dfs(row - 1, col);
        }
    }
    if (row < n_rows - 1) {
        if (!visited[row + 1][col] && maze[row + 1][col] == 0) {
            dfs(row + 1, col);
        }
    }
    if (col > 0) {
        if (!visited[row][col - 1] && maze[row][col - 1] == 0) {
            dfs(row, col - 1);
        }
    }
    if (col < n_cols - 1) {
        if (!visited[row][col + 1] && maze[row][col + 1] == 0) {
            dfs(row, col + 1);
        }
    }
}

int main() {
    srand(time(NULL));

    start_row = rand() % MAX_ROWS;
    start_col = rand() % MAX_COLS;
    end_row = rand() % MAX_ROWS;
    end_col = rand() % MAX_COLS;

    printf("Start: (%d, %d)\n", start_row, start_col);
    printf("End: (%d, %d)\n", end_row, end_col);

    fill_maze();
    clear_maze();

    int current_row = start_row;
    int current_col = start_col;

    while (1) {
        dfs(current_row, current_col);
        print_maze(MAX_ROWS, MAX_COLS);
        printf("Steps: %d\n", steps);
        if (current_row == end_row && current_col == end_col) {
            break;
        }

        int n_rows = MAX_ROWS;
        int n_cols = MAX_COLS;
        int i, j;
        int min_steps = MAX_STEPS;
        int min_steps_row = -1;
        int min_steps_col = -1;

        for (i = 0; i < n_rows; i++) {
            for (j = 0; j < n_cols; j++) {
                if (maze[i][j] == 0 && visited[i][j] == 0) {
                    int steps = steps + 1;
                    if (steps < min_steps) {
                        min_steps = steps;
                        min_steps_row = i;
                        min_steps_col = j;
                    }
                }
            }
        }

        if (min_steps_row == -1) {
            break;
        }

        current_row = min_steps_row;
        current_col = min_steps_col;
    }

    return 0;
}