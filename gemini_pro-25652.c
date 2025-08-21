//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

bool solved = false;

void print_maze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_move(int x, int y) {
    return x >= 0 && x < MAZE_HEIGHT && y >= 0 && y < MAZE_WIDTH && maze[x][y] != '#';
}

bool find_path(int x, int y) {
    if (solved) {
        return true;
    }

    if (!is_valid_move(x, y)) {
        return false;
    }

    maze[x][y] = '*';

    if (x == MAZE_HEIGHT - 1 && y == MAZE_WIDTH - 1) {
        solved = true;
        return true;
    }

    if (find_path(x + 1, y)) {
        return true;
    }

    if (find_path(x, y + 1)) {
        return true;
    }

    if (find_path(x - 1, y)) {
        return true;
    }

    if (find_path(x, y - 1)) {
        return true;
    }

    maze[x][y] = '.';

    return false;
}

int main() {
    printf("Initial maze:\n");
    print_maze();

    if (find_path(1, 1)) {
        printf("\nSolved maze:\n");
        print_maze();
    } else {
        printf("\nNo solution found.\n");
    }

    return 0;
}