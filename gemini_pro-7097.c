//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_SIZE 10

typedef struct {
    int x;
    int y;
} Coordinates;

bool is_valid_move(int maze[MAZE_SIZE][MAZE_SIZE], Coordinates *coordinates) {
    return coordinates->x >= 0 && coordinates->x < MAZE_SIZE &&
           coordinates->y >= 0 && coordinates->y < MAZE_SIZE &&
           maze[coordinates->x][coordinates->y] != 1;
}

bool find_path(int maze[MAZE_SIZE][MAZE_SIZE], Coordinates *start, Coordinates *end, Coordinates *path, int path_length) {
    if (start->x == end->x && start->y == end->y) {
        return true;
    }

    path[path_length] = *start;
    path_length++;

    Coordinates adjacent_coordinates[4] = {
        {start->x + 1, start->y},
        {start->x - 1, start->y},
        {start->x, start->y + 1},
        {start->x, start->y - 1}
    };

    for (int i = 0; i < 4; i++) {
        if (is_valid_move(maze, &adjacent_coordinates[i])) {
            maze[adjacent_coordinates[i].x][adjacent_coordinates[i].y] = 1;
            if (find_path(maze, &adjacent_coordinates[i], end, path, path_length)) {
                return true;
            }
            maze[adjacent_coordinates[i].x][adjacent_coordinates[i].y] = 0;
        }
    }

    path_length--;

    return false;
}

int main() {
    int maze[MAZE_SIZE][MAZE_SIZE] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0, 1, 1, 1, 1, 0},
        {0, 1, 0, 1, 0, 1, 0, 0, 1, 0},
        {0, 1, 0, 1, 0, 1, 1, 0, 1, 0},
        {0, 1, 0, 1, 0, 1, 0, 0, 1, 0},
        {0, 1, 0, 1, 0, 1, 0, 1, 1, 0},
        {0, 1, 1, 1, 0, 1, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 1, 0, 1, 1, 0},
        {0, 1, 1, 1, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    Coordinates start = {1, 1};
    Coordinates end = {8, 8};
    Coordinates path[MAZE_SIZE * MAZE_SIZE];
    int path_length = 0;

    if (find_path(maze, &start, &end, path, path_length)) {
        printf("Path found:\n");
        for (int i = 0; i < path_length; i++) {
            printf("(%d, %d)\n", path[i].x, path[i].y);
        }
    } else {
        printf("No path found.\n");
    }

    return 0;
}