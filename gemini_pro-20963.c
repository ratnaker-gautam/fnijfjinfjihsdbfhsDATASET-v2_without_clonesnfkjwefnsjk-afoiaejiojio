//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: random
#include <stdio.h>
#include <stdlib.h>

#define ROWS 5
#define COLS 5

typedef struct {
    int row;
    int col;
} Point;

int maze[ROWS][COLS] = {
    {1, 1, 1, 1, 1},
    {1, 0, 0, 0, 1},
    {1, 0, 1, 0, 1},
    {1, 0, 0, 0, 1},
    {1, 1, 1, 1, 1},
};

Point stack[ROWS * COLS];
int top = -1;

void push(Point p) {
    if (top < ROWS * COLS - 1) {
        stack[++top] = p;
    }
}

Point pop() {
    if (top >= 0) {
        return stack[top--];
    }

    return (Point){-1, -1};
}

int is_valid_move(Point p) {
    return p.row >= 0 && p.row < ROWS &&
           p.col >= 0 && p.col < COLS &&
           maze[p.row][p.col] == 0;
}

int find_route(Point start, Point end) {
    if (!is_valid_move(start)) {
        return 0;
    }

    if (start.row == end.row && start.col == end.col) {
        return 1;
    }

    push(start);

    while (top >= 0) {
        Point p = pop();

        if (p.row == end.row && p.col == end.col) {
            return 1;
        }

        Point north = {p.row - 1, p.col};
        if (is_valid_move(north)) {
            push(north);
        }

        Point east = {p.row, p.col + 1};
        if (is_valid_move(east)) {
            push(east);
        }

        Point south = {p.row + 1, p.col};
        if (is_valid_move(south)) {
            push(south);
        }

        Point west = {p.row, p.col - 1};
        if (is_valid_move(west)) {
            push(west);
        }
    }

    return 0;
}

int main() {
    Point start = {1, 1};
    Point end = {3, 3};

    if (find_route(start, end)) {
        printf("Route found!\n");
    } else {
        printf("No route found.\n");
    }

    return 0;
}