//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 25
#define COLS 80

enum {
    WALL = '#',
    FLOOR = '.',
    PLAYER = '@'
};

void generate_maze(char maze[ROWS][COLS]) {
    int x, y;

    for (y = 0; y < ROWS; ++y) {
        for (x = 0; x < COLS; ++x) {
            maze[y][x] = WALL;
        }
    }

    maze[0][0] = FLOOR;
    maze[ROWS - 1][COLS - 1] = FLOOR;

    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

    srand(time(NULL));
    int num_dirs = rand() % 4 + 1;

    for (int i = 0; i < num_dirs; ++i) {
        int dir_x = rand() % 2 == 0? 0 : 1;
        int dir_y = rand() % 2 == 0? 0 : 1;

        int x = 0, y = 0;
        while (maze[y][x] == WALL) {
            x += directions[i][0];
            y += directions[i][1];
        }

        maze[y][x] = FLOOR;
    }
}

void print_maze(const char maze[ROWS][COLS]) {
    for (int y = 0; y < ROWS; ++y) {
        for (int x = 0; x < COLS; ++x) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main() {
    char maze[ROWS][COLS];

    generate_maze(maze);
    print_maze(maze);

    return 0;
}