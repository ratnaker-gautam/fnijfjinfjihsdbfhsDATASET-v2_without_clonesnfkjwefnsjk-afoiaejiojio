//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    bool visited;
} MazeCell;

MazeCell maze[MAZE_WIDTH][MAZE_HEIGHT];

void initialize_maze() {
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze[i][j].position.x = i;
            maze[i][j].position.y = j;
            maze[i][j].visited = false;
        }
    }
}

bool is_valid_position(Position position) {
    return position.x >= 0 && position.x < MAZE_WIDTH && position.y >= 0 && position.y < MAZE_HEIGHT;
}

bool is_position_visited(Position position) {
    return maze[position.x][position.y].visited;
}

void mark_position_as_visited(Position position) {
    maze[position.x][position.y].visited = true;
}

bool is_path_to_exit(Position position) {
    if (!is_valid_position(position)) {
        return false;
    }

    if (is_position_visited(position)) {
        return false;
    }

    if (position.x == MAZE_WIDTH - 1 && position.y == MAZE_HEIGHT - 1) {
        return true;
    }

    mark_position_as_visited(position);

    bool path_found = false;

    // Check north
    Position north_position = {position.x, position.y + 1};
    path_found |= is_path_to_exit(north_position);

    // Check east
    Position east_position = {position.x + 1, position.y};
    path_found |= is_path_to_exit(east_position);

    // Check south
    Position south_position = {position.x, position.y - 1};
    path_found |= is_path_to_exit(south_position);

    // Check west
    Position west_position = {position.x - 1, position.y};
    path_found |= is_path_to_exit(west_position);

    return path_found;
}

int main() {
    initialize_maze();

    Position start_position = {0, 0};

    if (is_path_to_exit(start_position)) {
        printf("There is a path to the exit.\n");
    } else {
        printf("There is no path to the exit.\n");
    }

    return 0;
}