//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define WALL 0
#define PATH 1

typedef struct {
    int x, y;
} point;

bool is_valid(int maze[WIDTH][HEIGHT], int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        return false;
    if (maze[x][y] == WALL)
        return false;
    return true;
}

void print_maze(int maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (maze[i][j] == WALL)
                printf("#");
            else
                printf(" ");
        }
        printf("\n");
    }
}

void add_wall(point stack[100], int maze[WIDTH][HEIGHT], int len, point p) {
    maze[p.x][p.y] = WALL;
    stack[len].x = p.x;
    stack[len].y = p.y;
    len++;
}

bool backtrack(point stack[100], int maze[WIDTH][HEIGHT], int len) {
    if (len == 0)
        return false;

    int x = stack[len - 1].x;
    int y = stack[len - 1].y;
    maze[x][y] = PATH;

    point p = {x - 1, y};
    if (is_valid(maze, p.x, p.y)) {
        add_wall(stack, maze, len, p);
        return backtrack(stack, maze, len + 1);
    }

    p.x = x + 1;
    p.y = y;
    if (is_valid(maze, p.x, p.y)) {
        add_wall(stack, maze, len, p);
        return backtrack(stack, maze, len + 1);
    }

    p.x = x;
    p.y = y - 1;
    if (is_valid(maze, p.x, p.y)) {
        add_wall(stack, maze, len, p);
        return backtrack(stack, maze, len + 1);
    }

    p.x = x;
    p.y = y + 1;
    if (is_valid(maze, p.x, p.y)) {
        add_wall(stack, maze, len, p);
        return backtrack(stack, maze, len + 1);
    }

    len--;
    maze[x][y] = PATH;
    return false;
}

void generate_maze(int maze[WIDTH][HEIGHT]) {
    srand(time(NULL));

    point stack[100];
    int len = 0;
    add_wall(stack, maze, len, (point){1, 1});

    backtrack(stack, maze, len + 1);
}

int main() {
    int maze[WIDTH][HEIGHT] = {0};

    generate_maze(maze);
    printf("Maze generated:\n");
    print_maze(maze);

    return 0;
}