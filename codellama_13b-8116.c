//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: rigorous
/*
 * maze_route_finder.c
 *
 *  Created on: Feb 12, 2023
 *      Author: anon
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAZE_ROWS 10
#define MAZE_COLS 10

typedef struct {
    char maze[MAZE_ROWS][MAZE_COLS];
    int start_row;
    int start_col;
    int end_row;
    int end_col;
} Maze;

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    Position start;
    Position end;
} Path;

bool is_valid_position(Maze maze, Position position) {
    return position.row >= 0 && position.row < MAZE_ROWS &&
           position.col >= 0 && position.col < MAZE_COLS &&
           maze.maze[position.row][position.col] != '#';
}

bool is_goal_position(Maze maze, Position position) {
    return position.row == maze.end_row && position.col == maze.end_col;
}

void print_maze(Maze maze) {
    for (int row = 0; row < MAZE_ROWS; row++) {
        for (int col = 0; col < MAZE_COLS; col++) {
            printf("%c", maze.maze[row][col]);
        }
        printf("\n");
    }
}

void print_path(Path path) {
    printf("Path: ");
    for (int i = 0; i < path.start.row; i++) {
        printf("U");
    }
    for (int i = 0; i < path.start.col; i++) {
        printf("L");
    }
    for (int i = 0; i < path.end.row; i++) {
        printf("D");
    }
    for (int i = 0; i < path.end.col; i++) {
        printf("R");
    }
    printf("\n");
}

void find_path(Maze maze, Position start, Position end, Path *path) {
    if (is_goal_position(maze, start)) {
        path->start = start;
        path->end = end;
        return;
    }

    Position neighbors[4] = {{start.row - 1, start.col}, {start.row, start.col - 1},
                            {start.row + 1, start.col}, {start.row, start.col + 1}};

    for (int i = 0; i < 4; i++) {
        if (is_valid_position(maze, neighbors[i])) {
            find_path(maze, neighbors[i], end, path);
        }
    }
}

int main() {
    Maze maze = {
        {
            "#########",
            "#  #   #",
            "### ### ",
            "#    # #",
            "#####  #",
            "#   #  #",
            "##  # ###",
            "#    #  ",
            "### #  #",
            "##### #"
        },
        1, 1, 8, 8
    };

    Path path;
    find_path(maze, (Position){1, 1}, (Position){8, 8}, &path);
    print_maze(maze);
    print_path(path);

    return 0;
}