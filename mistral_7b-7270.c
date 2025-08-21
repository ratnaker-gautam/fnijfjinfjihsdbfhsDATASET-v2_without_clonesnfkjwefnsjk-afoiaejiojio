//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 21
#define HEIGHT 11
#define WALL 0
#define PATH 1

typedef struct {
    int x, y;
} point;

void print_maze(int maze[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            printf(maze[j][i] == WALL ? "\033[1m\033[40m##\033[0m" : " %c ", ".\033[1m"[maze[j][i] == PATH]);
        }
        printf("\n");
    }
}

void randomize_seed() {
    static bool initialized = false;
    if (!initialized) {
        unsigned int seed[3];
        seed[0] = time(NULL);
        seed[1] = (unsigned int) rand();
        seed[2] = (unsigned int) time(NULL) * (unsigned int) rand();
        srand(seed[0] ^ (seed[1] << 13) ^ (seed[2] >> 17));
        initialized = true;
    }
}

bool is_valid_move(int maze[WIDTH][HEIGHT], int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[x][y] == WALL;
}

void carve_passage(int maze[WIDTH][HEIGHT], int start_x, int start_y) {
    point stack[WIDTH * HEIGHT / 2];
    int top = 0;
    maze[start_x][start_y] = PATH;
    stack[top++] = (point) {start_x, start_y};
    while (top > 0) {
        point current = stack[--top];
        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};
        int direction = rand() % 4;
        int next_x = current.x + dx[direction], next_y = current.y + dy[direction];
        if (is_valid_move(maze, next_x, next_y)) {
            maze[next_x][next_y] = PATH;
            stack[top++] = (point) {next_x, next_y};
        }
    }
}

int main() {
    randomize_seed();
    int maze[WIDTH][HEIGHT];
    for (int i = 0; i < HEIGHT; ++i)
        for (int j = 0; j < WIDTH; ++j)
            maze[j][i] = WALL;
    int start_x = rand() % WIDTH, start_y = rand() % HEIGHT;
    carve_passage(maze, start_x, start_y);
    print_maze(maze);
    return 0;
}