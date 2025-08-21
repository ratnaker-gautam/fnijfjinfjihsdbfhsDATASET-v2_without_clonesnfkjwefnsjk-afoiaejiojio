//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define WIDTH 11
#define HEIGHT 11
#define START_X 1
#define START_Y 1

typedef struct {
    int x, y;
} Point;

bool is_valid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

bool maze[HEIGHT][WIDTH];
Point stack[HEIGHT * WIDTH / 2];
int top = 0;

void dfs(int x, int y) {
    maze[y][x] = true;

    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (!is_valid(x + dx, y + dy) || maze[y + dy][x + dx])
                continue;

            stack[top++] = (Point){x, y};
            dfs(x + dx, y + dy);
        }
    }
}

int main() {
    char maze_str[HEIGHT][WIDTH];

    memset(maze, 0, sizeof(maze));
    for (int y = 0; y < HEIGHT; ++y) {
        fgets(maze_str[y], WIDTH, stdin);
        for (int x = 0; x < WIDTH; ++x)
            maze[y][x] = isdigit(maze_str[y][x]) ? maze_str[y][x] - '0' : false;
    }

    if (!maze[START_Y][START_X]) {
        printf("Error: start cell is not a part of the maze\n");
        return 1;
    }

    dfs(START_X, START_Y);

    printf("Solution:\n");
    while (top >= 0) {
        Point p = stack[--top];
        printf("(%d, %d) ", p.x, p.y);
    }
    printf("\n");

    return 0;
}