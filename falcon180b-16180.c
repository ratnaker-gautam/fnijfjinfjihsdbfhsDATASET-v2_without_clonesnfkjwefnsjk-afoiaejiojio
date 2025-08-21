//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int maze[ROWS][COLS] = {0};
int start_x, start_y, end_x, end_y;

void generate_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = 1;
        }
    }
    start_x = rand() % ROWS;
    start_y = rand() % COLS;
    end_x = rand() % ROWS;
    end_y = rand() % COLS;
    maze[start_x][start_y] = 0;
    maze[end_x][end_y] = 0;
}

void print_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void solve_maze(int x, int y) {
    int dir[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int next_x, next_y;
    int count = 0;
    while (count < 4) {
        next_x = x + dir[count][0];
        next_y = y + dir[count][1];
        if (next_x >= 0 && next_x < ROWS && next_y >= 0 && next_y < COLS && maze[next_x][next_y] == 1) {
            maze[x][y] = count + 1;
            maze[next_x][next_y] = 0;
            x = next_x;
            y = next_y;
            count++;
        } else {
            count++;
        }
    }
}

int main() {
    srand(time(NULL));
    generate_maze();
    print_maze();
    solve_maze(start_x, start_y);
    print_maze();
    return 0;
}