//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: careful
/*
 * C Maze Route Finder Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    int rows;
    int cols;
    char maze[MAX_ROWS][MAX_COLS];
} Maze;

void print_maze(Maze maze) {
    for (int i = 0; i < maze.rows; i++) {
        for (int j = 0; j < maze.cols; j++) {
            printf("%c", maze.maze[i][j]);
        }
        printf("\n");
    }
}

int is_valid_position(Maze maze, Position pos) {
    if (pos.x < 0 || pos.x >= maze.rows || pos.y < 0 || pos.y >= maze.cols) {
        return 0;
    }
    if (maze.maze[pos.x][pos.y] == '#') {
        return 0;
    }
    return 1;
}

void find_path(Maze maze, Position start, Position end) {
    Position pos = start;
    while (pos.x != end.x || pos.y != end.y) {
        if (is_valid_position(maze, pos)) {
            printf("%d %d\n", pos.x, pos.y);
            maze.maze[pos.x][pos.y] = '#';
            if (pos.x == end.x && pos.y == end.y) {
                break;
            }
            if (pos.x < end.x) {
                pos.x++;
            } else if (pos.x > end.x) {
                pos.x--;
            }
            if (pos.y < end.y) {
                pos.y++;
            } else if (pos.y > end.y) {
                pos.y--;
            }
        } else {
            printf("Invalid position\n");
            break;
        }
    }
}

int main() {
    Maze maze = {
        .rows = 10,
        .cols = 10,
        .maze = {
            {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        }
    };
    Position start = {0, 0};
    Position end = {9, 9};
    find_path(maze, start, end);
    return 0;
}