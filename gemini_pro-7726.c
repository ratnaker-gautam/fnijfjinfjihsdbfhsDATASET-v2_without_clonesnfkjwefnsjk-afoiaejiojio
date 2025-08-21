//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_SIZE 10

typedef struct {
    int x;
    int y;
} point_t;

typedef struct {
    point_t start;
    point_t end;
    char maze[MAZE_SIZE][MAZE_SIZE];
} maze_t;

bool is_valid_move(maze_t *maze, point_t point) {
    return point.x >= 0 && point.x < MAZE_SIZE && point.y >= 0 && point.y < MAZE_SIZE && maze->maze[point.y][point.x] != '#';
}

bool find_path(maze_t *maze, point_t current, point_t goal) {
    if (current.x == goal.x && current.y == goal.y) {
        return true;
    }

    // Mark the current position as visited
    maze->maze[current.y][current.x] = '#';

    // Try all possible moves from the current position
    point_t moves[4] = {
        {current.x - 1, current.y},
        {current.x + 1, current.y},
        {current.x, current.y - 1},
        {current.x, current.y + 1}
    };

    for (int i = 0; i < 4; i++) {
        point_t next = moves[i];
        if (is_valid_move(maze, next) && find_path(maze, next, goal)) {
            return true;
        }
    }

    // No valid moves from the current position, backtrack
    maze->maze[current.y][current.x] = '.';
    return false;
}

int main() {
    // Initialize the maze
    maze_t maze = {
        .start = {0, 0},
        .end = {9, 9},
        .maze = {
            {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
            {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
            {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
            {'#', '.', '#', '.', '.', '.', '.', '#', '.', '#'},
            {'#', '.', '#', '.', '#', '#', '.', '#', '.', '#'},
            {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
            {'#', '#', '#', '#', '#', '#', '#', '#', '.', '#'},
            {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
            {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
            {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
        }
    };

    // Find the path through the maze
    bool found = find_path(&maze, maze.start, maze.end);

    // Print the result
    if (found) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}