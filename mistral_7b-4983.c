//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define WIDTH 25
#define HEIGHT 25

typedef struct {
    int x, y;
} point;

bool is_valid_move(int maze[WIDTH][HEIGHT], point current, point next) {
    return next.x >= 0 && next.x < WIDTH && next.y >= 0 && next.y < HEIGHT
           && maze[next.x][next.y] == 0;
}

void print_maze(int maze[WIDTH][HEIGHT], point start) {
    point stack[WIDTH * HEIGHT / 2];
    int top = 0;
    point current = start;
    maze[current.x][current.y] = 1;
    stack[top++] = current;

    while (top > 0) {
        current = stack[--top];
        printf("%c ", maze[current.x][current.y] == 0 ? '.' : '#');
        for (int dx = -2; dx <= 2; dx += 2) {
            for (int dy = -2; dy <= 2; dy += 2) {
                if (dx == 0 && dy == 0) continue;
                point next = {current.x + dx, current.y + dy};
                if (is_valid_move(maze, current, next)) {
                    maze[next.x][next.y] = 1;
                    stack[top++] = next;
                }
            }
        }
    }

    printf("\n");
}

int main() {
    srand(time(NULL));
    int maze[WIDTH][HEIGHT];
    for (size_t i = 0; i < WIDTH * HEIGHT; i++) maze[i / HEIGHT][i % HEIGHT] = 0;

    point start = {rand() % WIDTH, rand() % HEIGHT};
    maze[start.x][start.y] = 1;

    print_maze(maze, start);

    return 0;
}