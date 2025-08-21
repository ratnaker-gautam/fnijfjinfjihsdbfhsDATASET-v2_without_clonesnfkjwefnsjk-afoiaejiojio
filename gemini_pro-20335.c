//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Linus Torvalds style? I'll show you Linus Torvalds style!

// First, we need a maze. Let's make it a 10x10 one, just for kicks.
char maze[10][11] = {
    "XXXXXXXXXX",
    "X........X",
    "X.X.X.X.X",
    "X.X.X...X",
    "X.X.....X",
    "X.X.X.X.X",
    "X.X.....X",
    "X.X.X.X.X",
    "X........X",
    "XXXXXXXXXX",
};

// Now, let's define some constants.
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// And a few macros.
#define IS_WALL(x, y) (maze[y][x] == 'X')
#define IS_OPEN(x, y) (maze[y][x] == '.')
#define IS_START(x, y) (maze[y][x] == 'S')
#define IS_END(x, y) (maze[y][x] == 'E')

// And a couple of helper functions.
int is_valid_move(int x, int y) {
    return x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && !IS_WALL(x, y);
}

void print_maze(void) {
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

// Now, let's write the actual maze route finder.
int find_route(int x, int y) {
    // If we're at the end, we're done!
    if (IS_END(x, y)) {
        return 1;
    }

    // Otherwise, let's try all possible moves.
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            // But only if it's a valid move.
            if (is_valid_move(x + dx, y + dy)) {
                // And only if we haven't been there before.
                if (maze[y + dy][x + dx] != 'V') {
                    // Mark it as visited.
                    maze[y + dy][x + dx] = 'V';

                    // And try to find a route from there.
                    if (find_route(x + dx, y + dy)) {
                        return 1;
                    }

                    // If we didn't find a route, unmark it.
                    maze[y + dy][x + dx] = '.';
                }
            }
        }
    }

    // If we tried all possible moves and didn't find a route, then there isn't one.
    return 0;
}

int main(void) {
    // Find the starting position.
    int x, y;
    for (y = 0; y < MAZE_HEIGHT; y++) {
        for (x = 0; x < MAZE_WIDTH; x++) {
            if (IS_START(x, y)) {
                break;
            }
        }
    }

    // If we found the starting position, try to find a route from there.
    if (IS_START(x, y)) {
        if (find_route(x, y)) {
            printf("Found a route!\n");
            print_maze();
        } else {
            printf("No route found.\n");
        }
    } else {
        printf("No starting position found.\n");
    }

    return 0;
}