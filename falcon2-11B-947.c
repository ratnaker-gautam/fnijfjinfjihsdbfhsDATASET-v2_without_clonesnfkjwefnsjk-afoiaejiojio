//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    bool is_goal;
} Maze;

bool is_valid(int x, int y, Maze maze) {
    return x >= 0 && x < maze.x && y >= 0 && y < maze.y;
}

void print_maze(Maze maze) {
    for (int i = 0; i < maze.y; i++) {
        for (int j = 0; j < maze.x; j++) {
            if (is_valid(j, i, maze) && maze.is_goal) {
                printf("G");
            } else if (is_valid(j, i, maze)) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void print_path(Maze maze, int start_x, int start_y) {
    Maze current = {start_x, start_y, 0, 0, false};
    Maze next = {0, 0, 0, 0, false};
    bool found = false;
    int path_length = 0;
    int path[1000];

    while (!found) {
        if (current.x == maze.x - 1 && current.y == maze.y - 1) {
            found = true;
        } else if (current.is_goal) {
            found = true;
        } else {
            next.x = current.x + current.dx;
            next.y = current.y + current.dy;
            if (is_valid(next.x, next.y, maze) && maze.is_goal) {
                maze.is_goal = false;
                maze.dx = current.dx;
                maze.dy = current.dy;
                maze.x = next.x;
                maze.y = next.y;
                current = next;
                path_length++;
                path[path_length] = current.x;
                path[path_length + 1] = current.y;
            }
        }
    }

    printf("Path length: %d\n", path_length);
    printf("Path: ");
    for (int i = 0; i < path_length; i++) {
        printf("%d, ", path[i]);
    }
    printf("\n");
    print_maze(maze);
}

int main() {
    Maze maze = {10, 10, 1, 0, true};
    print_maze(maze);
    print_path(maze, 5, 5);
    return 0;
}