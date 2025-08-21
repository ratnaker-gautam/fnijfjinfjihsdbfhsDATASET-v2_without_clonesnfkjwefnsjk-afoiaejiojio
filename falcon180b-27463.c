//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int maze[ROWS][COLS];
int start_row, start_col, end_row, end_col;

void init_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = 0;
        }
    }
}

void draw_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void generate_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if ((i == 0 || i == ROWS - 1) && (j == 0 || j == COLS - 1)) {
                maze[i][j] = 1;
            } else {
                maze[i][j] = 0;
            }
        }
    }
    start_row = rand() % ROWS;
    start_col = rand() % COLS;
    end_row = rand() % ROWS;
    end_col = rand() % COLS;
    maze[start_row][start_col] = 2;
    maze[end_row][end_col] = 3;
}

void search_maze() {
    int dir[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int stack[ROWS * COLS];
    int top = 0;
    int i, j, k;

    stack[top++] = start_row * COLS + start_col;

    while (top > 0) {
        i = stack[top - 1] / COLS;
        j = stack[top - 1] % COLS;

        if (i == end_row && j == end_col) {
            printf("Found path:\n");
            while (top > 0) {
                printf("%d ", stack[--top] / COLS + 1);
            }
            printf("\n");
            exit(0);
        }

        for (k = 0; k < 4; k++) {
            int x = i + dir[k][0];
            int y = j + dir[k][1];

            if (x >= 0 && x < ROWS && y >= 0 && y < COLS && maze[x][y] == 0) {
                stack[top++] = x * COLS + y;
                maze[x][y] = 2;
            }
        }
    }

    printf("No path found.\n");
}

int main() {
    srand(time(NULL));
    init_maze();
    generate_maze();
    draw_maze();
    search_maze();
    return 0;
}