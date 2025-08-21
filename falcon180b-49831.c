//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define START_X 0
#define START_Y 0
#define END_X WIDTH - 1
#define END_Y HEIGHT - 1

int maze[HEIGHT][WIDTH];

void generate_maze() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            maze[y][x] = rand() % 2;
        }
    }
}

void print_maze() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (maze[y][x] == 1) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

int is_valid_move(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[y][x] == 0) {
        return 1;
    }
    return 0;
}

void solve_maze(int x, int y) {
    int dx[] = { 0, -1, 0, 1 };
    int dy[] = { 1, 0, -1, 0 };
    int i;

    maze[y][x] = 1;

    for (i = 0; i < 4; i++) {
        if (is_valid_move(x + dx[i], y + dy[i])) {
            solve_maze(x + dx[i], y + dy[i]);
        }
    }
}

int main() {
    srand(time(NULL));
    generate_maze();
    print_maze();
    solve_maze(START_X, START_Y);
    print_maze();
    return 0;
}