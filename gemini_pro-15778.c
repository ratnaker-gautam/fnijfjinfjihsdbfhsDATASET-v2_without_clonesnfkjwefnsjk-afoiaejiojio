//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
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

typedef struct {
    int x;
    int y;
} Point;

Point stack[MAZE_WIDTH * MAZE_HEIGHT];
int stack_top = 0;

int visited[MAZE_HEIGHT][MAZE_WIDTH];

void push(Point p) {
    stack[stack_top++] = p;
}

Point pop() {
    return stack[--stack_top];
}

int is_valid(Point p) {
    return p.x >= 0 && p.x < MAZE_WIDTH && p.y >= 0 && p.y < MAZE_HEIGHT && maze[p.y][p.x] == 0 && !visited[p.y][p.x];
}

int main() {
    Point start = {0, 0};
    Point end = {MAZE_WIDTH - 1, MAZE_HEIGHT - 1};

    push(start);

    while (stack_top > 0) {
        Point p = pop();

        if (p.x == end.x && p.y == end.y) {
            printf("Path found:\n");
            while (stack_top > 0) {
                Point p = pop();
                printf("(%d, %d)\n", p.x, p.y);
            }
            return 0;
        }

        visited[p.y][p.x] = 1;

        Point neighbors[4] = {
            {p.x, p.y - 1}, // Up
            {p.x + 1, p.y}, // Right
            {p.x, p.y + 1}, // Down
            {p.x - 1, p.y}  // Left
        };

        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];
            if (is_valid(neighbor)) {
                push(neighbor);
            }
        }
    }

    printf("No path found.\n");
    return 1;
}