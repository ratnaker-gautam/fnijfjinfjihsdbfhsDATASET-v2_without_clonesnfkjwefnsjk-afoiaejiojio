//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100

enum tile_type {
    EMPTY = 0,
    WALL = 1,
    PATH = 2
};

enum direction {
    UP = 0,
    DOWN = 1,
    LEFT = 2,
    RIGHT = 3
};

void generate_maze(char maze[HEIGHT][WIDTH], int start_x, int start_y) {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            maze[i][j] = WALL;
        }
    }

    maze[start_y][start_x] = PATH;

    int x = start_x;
    int y = start_y;
    int dx = 0;
    int dy = -1;

    while (1) {
        if (dx == 0 && dy == -1) {
            dx = (rand() % 3) - 1;
            dy = 0;
        }

        int nx = x + dx;
        int ny = y + dy;

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == WALL) {
            maze[y][x] |= (1 << dy);
            maze[ny][nx] |= (1 << (dy + 1));

            x = nx;
            y = ny;
        } else {
            if (dx == 0 && dy == -1) {
                dy = (rand() % 3) - 1;
            }

            dx = (rand() % 3) - 1;
            dy = 0;
        }
    }
}

void print_maze(const char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            switch (maze[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case WALL:
                    printf("#");
                    break;
                case PATH:
                    printf(".");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    char maze[HEIGHT][WIDTH];
    generate_maze(maze, 0, 0);
    print_maze(maze);

    return 0;
}