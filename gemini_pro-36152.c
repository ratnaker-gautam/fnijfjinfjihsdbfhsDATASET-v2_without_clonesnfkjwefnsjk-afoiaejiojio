//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 10

typedef struct {
    int x, y;
} Point;

int maze[MAZE_SIZE][MAZE_SIZE] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

Point stack[MAZE_SIZE * MAZE_SIZE];
int top = -1;

int is_valid(Point p) {
    return p.x >= 0 && p.x < MAZE_SIZE && p.y >= 0 && p.y < MAZE_SIZE && maze[p.x][p.y] == 0;
}

void push(Point p) {
    stack[++top] = p;
}

Point pop() {
    return stack[top--];
}

int main() {
    Point start = {1, 1};
    Point end = {8, 8};

    push(start);

    while (top >= 0) {
        Point current = pop();

        if (current.x == end.x && current.y == end.y) {
            printf("Path found:\n");
            while (top >= 0) {
                Point p = pop();
                printf("(%d, %d)\n", p.x, p.y);
            }
            return 0;
        }

        Point north = {current.x, current.y - 1};
        Point east = {current.x + 1, current.y};
        Point south = {current.x, current.y + 1};
        Point west = {current.x - 1, current.y};

        if (is_valid(north)) {
            push(north);
        }
        if (is_valid(east)) {
            push(east);
        }
        if (is_valid(south)) {
            push(south);
        }
        if (is_valid(west)) {
            push(west);
        }
    }

    printf("No path found.\n");

    return 0;
}