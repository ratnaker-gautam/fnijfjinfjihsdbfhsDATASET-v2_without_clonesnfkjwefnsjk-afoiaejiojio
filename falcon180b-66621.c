//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS];
int start_row, start_col, end_row, end_col;

void generate_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = 1;
        }
    }
    start_row = rand() % ROWS;
    start_col = rand() % COLS;
    end_row = rand() % ROWS;
    end_col = rand() % COLS;
    maze[start_row][start_col] = 0;
    maze[end_row][end_col] = 0;
    int count = 0;
    while (count < 5) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (maze[x][y] == 1) {
            maze[x][y] = 0;
            count++;
        }
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("# ");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void find_route(int row, int col) {
    if (row == end_row && col == end_col) {
        printf("Route found!\n");
        return;
    }
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }
    if (maze[row][col] == 1) {
        return;
    }
    maze[row][col] = 1;
    find_route(row - 1, col);
    find_route(row + 1, col);
    find_route(row, col - 1);
    find_route(row, col + 1);
}

int main() {
    srand(time(NULL));
    generate_maze();
    print_maze();
    find_route(start_row, start_col);
    return 0;
}