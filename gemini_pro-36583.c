//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 10

int maze[MAZE_SIZE][MAZE_SIZE] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

int stack[MAZE_SIZE * MAZE_SIZE];
int top = -1;

void push(int x, int y) {
    stack[++top] = x;
    stack[++top] = y;
}

void pop(int *x, int *y) {
    *x = stack[top--];
    *y = stack[top--];
}

int main() {
    int x = 1, y = 1;
    int dx[] = {0, 1, 0, -1};
    int dy[] = {1, 0, -1, 0};
    int dir = 0;
    int found = 0;

    while (!found) {
        if (x == MAZE_SIZE - 2 && y == MAZE_SIZE - 2) {
            found = 1;
            break;
        }

        while (dir < 4 && !found) {
            int nx = x + dx[dir];
            int ny = y + dy[dir];

            if (nx >= 0 && nx < MAZE_SIZE && ny >= 0 && ny < MAZE_SIZE && maze[nx][ny] == 0) {
                push(x, y);
                x = nx;
                y = ny;
                dir = 0;
            } else {
                dir++;
            }
        }

        if (dir == 4) {
            pop(&x, &y);
            dir = (dir + 1) % 4;
        }
    }

    if (found) {
        printf("Found a path through the maze!\n");
    } else {
        printf("No path through the maze!\n");
    }

    return 0;
}