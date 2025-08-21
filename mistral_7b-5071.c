//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11
#define WALL 0
#define PATH 1
#define START 2
#define END 3

typedef struct {
    int x;
    int y;
} point;

bool isValid(int maze[WIDTH][HEIGHT], int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return false;
    if (maze[x][y] == WALL) return false;
    return true;
}

void printMaze(int maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(maze[j][i] == WALL ? "#" : " ");
        }
        printf("\n");
    }
}

void recursiveBacktracking(int maze[WIDTH][HEIGHT], point stack[WIDTH * HEIGHT], int top, int x, int y) {
    maze[x][y] = PATH;
    stack[top++] = (point){x, y};

    point next;
    while (true) {
        bool foundNext = false;

        next.x = x + 2 * (y >= x ? -1 : 1);
        next.y = y + 2 * (x > y ? -1 : 1);

        if (isValid(maze, next.x, next.y)) {
            recursiveBacktracking(maze, stack, top, next.x, next.y);
            maze[x][y] = WALL;
            top--;
            break;
        }

        if (top > 0) {
            x = stack[--top].x;
            y = stack[--top].y;
        } else {
            maze[x][y] = END;
            return;
        }
    }
}

int main() {
    srand(time(NULL));

    int maze[WIDTH][HEIGHT];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[j][i] = WALL;
        }
        maze[0][i] = START;
        maze[WIDTH - 1][i] = WALL;
    }

    point stack[WIDTH * HEIGHT];
    int top = 0;

    recursiveBacktracking(maze, stack, top, 1, 1);

    printf("Generated Maze:\n");
    printMaze(maze);

    return 0;
}