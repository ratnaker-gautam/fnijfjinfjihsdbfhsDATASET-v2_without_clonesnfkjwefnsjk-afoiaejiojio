//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define ROWS 10
#define COLS 10

char maze[ROWS][COLS];
int start_x, start_y;
int end_x, end_y;
int path[ROWS][COLS];

void generate_maze() {
    int x, y;
    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            maze[x][y] = rand() % 2? '.' : '#';
        }
    }
    start_x = 0;
    start_y = rand() % ROWS;
    end_x = COLS - 1;
    end_y = rand() % ROWS;
    maze[start_x][start_y] = 'S';
    maze[end_x][end_y] = 'E';
}

void print_maze() {
    int x, y;
    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            printf("%c", maze[x][y]);
        }
        printf("\n");
    }
}

void find_path(int x, int y) {
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
        return;
    }
    if (maze[x][y] == 'E') {
        path[x][y] = 1;
        return;
    }
    if (maze[x][y] == '#') {
        return;
    }
    path[x][y] = 0;
    find_path(x + 1, y);
    find_path(x - 1, y);
    find_path(x, y + 1);
    find_path(x, y - 1);
}

int main() {
    srand(time(NULL));
    generate_maze();
    find_path(start_x, start_y);
    print_maze();
    return 0;
}