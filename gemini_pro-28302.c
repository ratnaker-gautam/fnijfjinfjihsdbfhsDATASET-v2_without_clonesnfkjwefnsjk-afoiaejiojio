//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 0, 0, 1},
    {1, 0, 1, 0, 0, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 0, 0, 1},
    {1, 0, 1, 1, 1, 0, 1, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

typedef struct {
    int x;
    int y;
} position;

position start = {0, 0};
position end = {9, 9};

int is_valid_position(position pos) {
    return pos.x >= 0 && pos.x < ROWS && pos.y >= 0 && pos.y < COLS;
}

int is_free_position(position pos) {
    return maze[pos.x][pos.y] == 0;
}

int is_exit_position(position pos) {
    return pos.x == end.x && pos.y == end.y;
}

int find_path(position current_pos, position *path, int path_size) {
    if (is_exit_position(current_pos)) {
        return 1;
    }

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }

            position next_pos = {current_pos.x + i, current_pos.y + j};

            if (is_valid_position(next_pos) && is_free_position(next_pos)) {
                path[path_size] = next_pos;

                if (find_path(next_pos, path, path_size + 1)) {
                    return 1;
                }
            }
        }
    }

    return 0;
}

void print_path(position *path, int path_size) {
    for (int i = 0; i < path_size; i++) {
        printf("(%d, %d)\n", path[i].x, path[i].y);
    }
}

int main() {
    position path[ROWS * COLS];
    int path_size = 0;

    if (find_path(start, path, path_size)) {
        printf("Path found:\n");
        print_path(path, path_size + 1);
    } else {
        printf("No path found\n");
    }

    return 0;
}