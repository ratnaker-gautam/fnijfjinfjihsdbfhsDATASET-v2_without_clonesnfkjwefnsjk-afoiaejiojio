//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <ctype.h>

#define MAZE_SIZE 25
#define START_X 5
#define START_Y 5
#define GOAL_X 20
#define GOAL_Y 20

typedef struct {
    int x, y;
} point;

bool is_valid_move(int maze[MAZE_SIZE][MAZE_SIZE], point current, point next) {
    return next.x >= 0 && next.x < MAZE_SIZE && next.y >= 0 && next.y < MAZE_SIZE
        && maze[next.y][next.x] != 1;
}

void print_maze(int maze[MAZE_SIZE][MAZE_SIZE], point current) {
    for (int i = 0; i < MAZE_SIZE; ++i) {
        for (int j = 0; j < MAZE_SIZE; ++j) {
            if (i == current.y && j == current.x)
                printf(" %c ", '♥');
            else
                printf(" %d ", maze[i][j]);
        }
        printf("\n");
    }
}

bool find_path(int maze[MAZE_SIZE][MAZE_SIZE], point start, point goal) {
    point stack[MAZE_SIZE * MAZE_SIZE];
    int top = -1;
    point current = start;
    maze[current.y][current.x] = 2;

    stack[++top] = current;

    while (top >= 0) {
        current = stack[top--];

        if (current.x == goal.x && current.y == goal.y) {
            while (top >= 0) {
                point p = stack[top];
                maze[p.y][p.x] = 0;
                top--;
            }
            print_maze(maze, goal);
            return true;
        }

        point next;
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                if (dx == 0 && dy == 0) continue;
                next.x = current.x + dx;
                next.y = current.y + dy;

                if (is_valid_move(maze, current, next)) {
                    stack[++top] = next;
                    maze[next.y][next.x] = 2;
                    current = next;
                    break;
                }
            }
        }
    }

    return false;
}

int main() {
    int maze[MAZE_SIZE][MAZE_SIZE];

    srand(time(NULL));

    for (int i = 0; i < MAZE_SIZE; ++i) {
        for (int j = 0; j < MAZE_SIZE; ++j) {
            maze[i][j] = rand() % 3;
        }
    }

    maze[START_Y][START_X] = 0;
    maze[GOAL_Y][GOAL_X] = 3;

    point start = {START_X, START_Y};
    point goal = {GOAL_X, GOAL_Y};

    if (!find_path(maze, start, goal)) {
        printf("Couldn't find a path to the goal.\n");
    }

    return 0;
}