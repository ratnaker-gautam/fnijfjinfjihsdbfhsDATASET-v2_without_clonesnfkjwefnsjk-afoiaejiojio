//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

typedef struct point {
    int x, y;
} point;

int maze[10][10] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 1, 0, 1},
    {1, 0, 1, 1, 1, 0, 1, 1, 1, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 1, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 1, 0, 1},
    {1, 1, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

point stack[100];
int top = -1;

int push(point p) {
    if (top == 99) {
        return -1;
    }
    stack[++top] = p;
    return 0;
}

point pop() {
    if (top == -1) {
        return (point){-1, -1};
    }
    return stack[top--];
}

int is_valid(point p) {
    return p.x >= 0 && p.x < 10 && p.y >= 0 && p.y < 10 && maze[p.x][p.y] == 0;
}

void print_maze() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int find_route(point start, point end) {
    if (!is_valid(start) || !is_valid(end)) {
        return -1;
    }

    push(start);

    while (top != -1) {
        point p = pop();
        maze[p.x][p.y] = 2;

        if (p.x == end.x && p.y == end.y) {
            return 0;
        }

        point neighbours[] = {{p.x-1, p.y}, {p.x+1, p.y}, {p.x, p.y-1}, {p.x, p.y+1}};
        for (int i = 0; i < 4; i++) {
            if (is_valid(neighbours[i])) {
                push(neighbours[i]);
            }
        }
    }

    return -1;
}

int main() {
    point start = {1, 1};
    point end = {8, 8};

    if (find_route(start, end) == 0) {
        printf("Route found!\n");
        print_maze();
    } else {
        printf("No route found!\n");
    }

    return 0;
}