//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point start;
    Point end;
    int width;
    int height;
    char **maze;
} Maze;

bool is_valid_point(Maze *maze, Point point) {
    return point.x >= 0 && point.x < maze->width && point.y >= 0 && point.y < maze->height && maze->maze[point.y][point.x] != '#';
}

bool find_path(Maze *maze, Point start, Point end, Point *path, int path_length) {
    if (start.x == end.x && start.y == end.y) {
        return true;
    }

    path[path_length] = start;
    path_length++;

    if (is_valid_point(maze, (Point){start.x + 1, start.y})) {
        if (find_path(maze, (Point){start.x + 1, start.y}, end, path, path_length)) {
            return true;
        }
    }

    if (is_valid_point(maze, (Point){start.x - 1, start.y})) {
        if (find_path(maze, (Point){start.x - 1, start.y}, end, path, path_length)) {
            return true;
        }
    }

    if (is_valid_point(maze, (Point){start.x, start.y + 1})) {
        if (find_path(maze, (Point){start.x, start.y + 1}, end, path, path_length)) {
            return true;
        }
    }

    if (is_valid_point(maze, (Point){start.x, start.y - 1})) {
        if (find_path(maze, (Point){start.x, start.y - 1}, end, path, path_length)) {
            return true;
        }
    }

    path_length--;
    return false;
}

int main() {
    Maze maze = {
        .start = {0, 0},
        .end = {4, 4},
        .width = 5,
        .height = 5,
        .maze = (char *[]){
            "#####",
            "#...#",
            "#...#",
            "#...#",
            "#####"
        }
    };

    Point path[maze.width * maze.height];
    int path_length = 0;

    if (find_path(&maze, maze.start, maze.end, path, path_length)) {
        for (int i = 0; i < path_length; i++) {
            printf("(%d, %d)\n", path[i].x, path[i].y);
        }
    } else {
        printf("No path found.\n");
    }

    return 0;
}