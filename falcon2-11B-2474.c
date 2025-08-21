//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point start;
    Point goal;
    int width;
    int height;
} Maze;

void print_maze(Maze maze) {
    int width = maze.width;
    int height = maze.height;
    Point start = maze.start;
    Point goal = maze.goal;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int dist = hypot(x - start.x, y - start.y);
            if (dist <= hypot(goal.x - start.x, goal.y - start.y)) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void find_maze_route(Maze maze) {
    Point start = maze.start;
    Point goal = maze.goal;
    int width = maze.width;
    int height = maze.height;

    int start_x = start.x;
    int start_y = start.y;
    int goal_x = goal.x;
    int goal_y = goal.y;

    bool found_path = false;
    int x = start_x;
    int y = start_y;
    int dx = 0;
    int dy = 0;

    while (!found_path) {
        if (x == goal_x && y == goal_y) {
            found_path = true;
        } else if (x > goal_x) {
            dx = -1;
        } else if (x < goal_x) {
            dx = 1;
        } else if (y > goal_y) {
            dy = -1;
        } else if (y < goal_y) {
            dy = 1;
        }

        x += dx;
        y += dy;

        if (x < 0 || x >= width || y < 0 || y >= height) {
            dx = 0;
            dy = 0;
            x = start_x;
            y = start_y;
        }
    }
}

int main() {
    Maze maze;
    maze.start.x = 0;
    maze.start.y = 0;
    maze.goal.x = 3;
    maze.goal.y = 3;
    maze.width = 4;
    maze.height = 4;

    printf("Maze:\n");
    print_maze(maze);
    printf("Maze route:\n");
    find_maze_route(maze);
    return 0;
}