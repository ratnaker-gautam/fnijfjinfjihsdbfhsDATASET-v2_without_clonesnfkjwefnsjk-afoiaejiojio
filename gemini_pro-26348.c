//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

struct Point {
    int x;
    int y;
};

struct Maze {
    int size;
    int maze[MAX_SIZE][MAX_SIZE];
    struct Point start;
    struct Point end;
};

bool is_valid_move(struct Maze *maze, int x, int y) {
    return x >= 0 && x < maze->size && y >= 0 && y < maze->size && maze->maze[x][y] == 0;
}

bool find_path(struct Maze *maze, struct Point *current, struct Point *end) {
    if (current->x == end->x && current->y == end->y) {
        return true;
    }

    if (is_valid_move(maze, current->x + 1, current->y)) {
        current->x++;
        if (find_path(maze, current, end)) {
            return true;
        }
        current->x--;
    }

    if (is_valid_move(maze, current->x - 1, current->y)) {
        current->x--;
        if (find_path(maze, current, end)) {
            return true;
        }
        current->x++;
    }

    if (is_valid_move(maze, current->x, current->y + 1)) {
        current->y++;
        if (find_path(maze, current, end)) {
            return true;
        }
        current->y--;
    }

    if (is_valid_move(maze, current->x, current->y - 1)) {
        current->y--;
        if (find_path(maze, current, end)) {
            return true;
        }
        current->y++;
    }

    return false;
}

int main() {
    struct Maze maze = {
        .size = 10,
        .maze = {
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
            {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
            {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
            {0, 1, 0, 1, 1, 1, 1, 0, 1, 0},
            {0, 1, 0, 1, 0, 0, 1, 0, 1, 0},
            {0, 1, 0, 1, 0, 1, 1, 0, 1, 0},
            {0, 1, 0, 1, 0, 1, 0, 0, 1, 0},
            {0, 1, 0, 1, 0, 1, 0, 1, 1, 0},
            {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        },
        .start = {1, 1},
        .end = {8, 8},
    };

    struct Point current = maze.start;

    if (find_path(&maze, &current, &maze.end)) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}