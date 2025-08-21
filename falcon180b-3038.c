//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS];
int start_row, start_col;
int end_row, end_col;

void generate_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    start_row = rand() % ROWS;
    start_col = rand() % COLS;
    while (maze[start_row][start_col] == 1) {
        start_row = rand() % ROWS;
        start_col = rand() % COLS;
    }
    end_row = rand() % ROWS;
    end_col = rand() % COLS;
    while (maze[end_row][end_col] == 1) {
        end_row = rand() % ROWS;
        end_col = rand() % COLS;
    }
    maze[start_row][start_col] = 2;
    maze[end_row][end_col] = 3;
}

void print_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else if (maze[i][j] == 2) {
                printf("S");
            } else if (maze[i][j] == 3) {
                printf("E");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void find_path(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS || maze[row][col] == 1) {
        return;
    }
    if (row == end_row && col == end_col) {
        printf("Path found:\n");
        int path_row = row;
        int path_col = col;
        while (path_row!= start_row || path_col!= start_col) {
            if (maze[path_row][path_col] == 2) {
                printf("S");
            } else if (maze[path_row][path_col] == 3) {
                printf("E");
            } else {
                printf(" ");
            }
            path_row--;
            path_col--;
        }
        printf("\n");
        return;
    }
    maze[row][col] = 2;
    find_path(row - 1, col);
    find_path(row + 1, col);
    find_path(row, col - 1);
    find_path(row, col + 1);
    maze[row][col] = 0;
}

int main() {
    srand(time(NULL));
    generate_maze();
    print_maze();
    find_path(start_row, start_col);
    return 0;
}