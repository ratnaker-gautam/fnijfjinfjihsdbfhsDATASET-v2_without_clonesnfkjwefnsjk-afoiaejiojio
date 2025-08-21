//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 5

typedef struct {
    int x;
    int y;
} point;

int maze[MAZE_SIZE][MAZE_SIZE] = {
    {1, 1, 1, 1, 1},
    {1, 0, 0, 0, 1},
    {1, 0, 1, 0, 1},
    {1, 0, 0, 0, 1},
    {1, 1, 1, 1, 1}
};

point stack[MAZE_SIZE * MAZE_SIZE];
int top = -1;

void push(point p) {
    stack[++top] = p;
}

point pop() {
    return stack[top--];
}

int is_valid(point p) {
    return p.x >= 0 && p.x < MAZE_SIZE && p.y >= 0 && p.y < MAZE_SIZE && maze[p.x][p.y] == 0;
}

void print_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int find_path(point start, point end) {
    push(start);

    while (top >= 0) {
        point current = pop();

        if (current.x == end.x && current.y == end.y) {
            return 1;
        }

        point next;

        next.x = current.x + 1;
        next.y = current.y;
        if (is_valid(next)) {
            push(next);
        }

        next.x = current.x - 1;
        next.y = current.y;
        if (is_valid(next)) {
            push(next);
        }

        next.x = current.x;
        next.y = current.y + 1;
        if (is_valid(next)) {
            push(next);
        }

        next.x = current.x;
        next.y = current.y - 1;
        if (is_valid(next)) {
            push(next);
        }
    }

    return 0;
}

int main() {
    point start = {0, 0};
    point end = {4, 4};

    printf("Initial maze:\n");
    print_maze();

    if (find_path(start, end)) {
        printf("Path found:\n");
        print_maze();
    } else {
        printf("No path found.\n");
    }

    return 0;
}