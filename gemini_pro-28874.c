//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int x;
    int y;
} Point;

void print_maze(int maze[][MAX_SIZE], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int maze[][MAX_SIZE], int size, Point point) {
    return point.x >= 0 && point.x < size && point.y >= 0 && point.y < size && maze[point.x][point.y] != 1;
}

int find_route(int maze[][MAX_SIZE], int size, Point start, Point end) {
    int visited[MAX_SIZE][MAX_SIZE] = {0};
    Point queue[MAX_SIZE * MAX_SIZE];
    int front = 0;
    int rear = 0;

    queue[rear++] = start;
    visited[start.x][start.y] = 1;

    while (front != rear) {
        Point current = queue[front++];

        if (current.x == end.x && current.y == end.y) {
            return 1;
        }

        Point next;
        next.x = current.x + 1;
        next.y = current.y;
        if (is_valid_move(maze, size, next) && !visited[next.x][next.y]) {
            queue[rear++] = next;
            visited[next.x][next.y] = 1;
        }

        next.x = current.x - 1;
        next.y = current.y;
        if (is_valid_move(maze, size, next) && !visited[next.x][next.y]) {
            queue[rear++] = next;
            visited[next.x][next.y] = 1;
        }

        next.x = current.x;
        next.y = current.y + 1;
        if (is_valid_move(maze, size, next) && !visited[next.x][next.y]) {
            queue[rear++] = next;
            visited[next.x][next.y] = 1;
        }

        next.x = current.x;
        next.y = current.y - 1;
        if (is_valid_move(maze, size, next) && !visited[next.x][next.y]) {
            queue[rear++] = next;
            visited[next.x][next.y] = 1;
        }
    }

    return 0;
}

int main() {
    int maze[MAX_SIZE][MAX_SIZE] = {
        {0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    Point start = {0, 0};
    Point end = {9, 9};

    int result = find_route(maze, MAX_SIZE, start, end);

    if (result) {
        printf("The maze has a route from (%d, %d) to (%d, %d).\n", start.x, start.y, end.x, end.y);
    } else {
        printf("The maze does not have a route from (%d, %d) to (%d, %d).\n", start.x, start.y, end.x, end.y);
    }

    return 0;
}