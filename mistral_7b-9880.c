//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#define WIDTH 25
#define HEIGHT 25

typedef struct {
    int x, y;
} point;

void print_maze(bool maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j)
            printf(maze[i][j] ? "  ##  " : "  .  ");
        printf("\n");
    }
}

void randomize_seed() {
    unsigned int seed[4];
    seed[0] = (unsigned int)time(NULL);
    seed[1] = (unsigned int)getpid();
    seed[2] = (unsigned int)getppid();
    seed[3] = (unsigned int)getenv("TZ");
    srand(seed[0] ^ seed[1] ^ seed[2] ^ seed[3]);
}

void recursive_backtracking(bool maze[WIDTH][HEIGHT], point current, point previous) {
    int directions[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

    for (int i = 0; i < 4; ++i) {
        int next_x = current.x + directions[i][0];
        int next_y = current.y + directions[i][1];

        if (next_x >= 0 && next_x < WIDTH && next_y >= 0 && next_y < HEIGHT &&
            !maze[next_y][next_x]) {

            maze[next_y][next_x] = true;
            recursive_backtracking(maze, (point){next_x, next_y}, current);
        }
    }

    if (!previous.x || !previous.y || maze[previous.y][previous.x] ||
        (current.x == previous.x && abs(current.y - previous.y) > 1)) {

        maze[current.y][current.x] = false;
    }
}

int main() {
    randomize_seed();
    bool maze[WIDTH][HEIGHT] = {false};
    point start = {rand() % WIDTH, rand() % HEIGHT};

    maze[start.y][start.x] = true;
    recursive_backtracking(maze, start, (point){-1, -1});

    print_maze(maze);

    return 0;
}