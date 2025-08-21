//Code Llama-13B DATASET v1.0 Category: Pathfinding algorithms ; Style: inquisitive
/*
* C Program to implement Inquisitive Pathfinding Algorithm
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define N 100
#define M 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point start;
    Point goal;
    int size;
    int visited[N][M];
    int path[N][M];
} Maze;

void init(Maze *maze, int size) {
    maze->size = size;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            maze->visited[i][j] = 0;
            maze->path[i][j] = -1;
        }
    }
}

void print(Maze *maze) {
    for (int i = 0; i < maze->size; i++) {
        for (int j = 0; j < maze->size; j++) {
            if (maze->path[i][j] == -1) {
                printf("X ");
            } else {
                printf("%d ", maze->path[i][j]);
            }
        }
        printf("\n");
    }
}

bool is_valid(Maze *maze, Point p) {
    return p.x >= 0 && p.x < maze->size && p.y >= 0 && p.y < maze->size;
}

bool is_goal(Maze *maze, Point p) {
    return p.x == maze->goal.x && p.y == maze->goal.y;
}

Point get_next(Maze *maze, Point p) {
    Point next;
    next.x = p.x + (rand() % 3 - 1);
    next.y = p.y + (rand() % 3 - 1);
    if (!is_valid(maze, next)) {
        return p;
    }
    return next;
}

void pathfinding(Maze *maze) {
    Point current;
    current.x = maze->start.x;
    current.y = maze->start.y;
    maze->path[current.x][current.y] = 0;
    while (!is_goal(maze, current)) {
        Point next = get_next(maze, current);
        if (maze->path[next.x][next.y] == -1) {
            maze->path[next.x][next.y] = maze->path[current.x][current.y] + 1;
        }
        current = next;
    }
}

int main() {
    Maze maze;
    init(&maze, N);
    maze.start.x = 0;
    maze.start.y = 0;
    maze.goal.x = maze.size - 1;
    maze.goal.y = maze.size - 1;
    pathfinding(&maze);
    print(&maze);
    return 0;
}