//Code Llama-13B DATASET v1.0 Category: Pathfinding algorithms ; Style: Ada Lovelace
// Ada Lovelace Pathfinding Algorithm Example Program
#include <stdio.h>
#include <stdlib.h>

#define MAX_GRID_SIZE 100
#define PATH_FOUND 1
#define PATH_NOT_FOUND 0

int grid[MAX_GRID_SIZE][MAX_GRID_SIZE];
int visited[MAX_GRID_SIZE][MAX_GRID_SIZE];
int start_x, start_y, end_x, end_y;

void init_grid() {
    for (int i = 0; i < MAX_GRID_SIZE; i++) {
        for (int j = 0; j < MAX_GRID_SIZE; j++) {
            grid[i][j] = 0;
            visited[i][j] = 0;
        }
    }
}

int is_valid_position(int x, int y) {
    return (x >= 0 && x < MAX_GRID_SIZE && y >= 0 && y < MAX_GRID_SIZE);
}

int is_wall(int x, int y) {
    return grid[x][y] == 1;
}

int is_visited(int x, int y) {
    return visited[x][y] == 1;
}

void mark_visited(int x, int y) {
    visited[x][y] = 1;
}

int find_path(int x, int y, int path[]) {
    if (x == end_x && y == end_y) {
        path[0] = x;
        path[1] = y;
        return PATH_FOUND;
    }

    int next_x = x;
    int next_y = y;

    if (is_wall(next_x, next_y)) {
        return PATH_NOT_FOUND;
    }

    mark_visited(next_x, next_y);

    if (is_valid_position(next_x + 1, next_y) && !is_visited(next_x + 1, next_y)) {
        next_x++;
    } else if (is_valid_position(next_x, next_y + 1) && !is_visited(next_x, next_y + 1)) {
        next_y++;
    } else if (is_valid_position(next_x - 1, next_y) && !is_visited(next_x - 1, next_y)) {
        next_x--;
    } else if (is_valid_position(next_x, next_y - 1) && !is_visited(next_x, next_y - 1)) {
        next_y--;
    } else {
        return PATH_NOT_FOUND;
    }

    return find_path(next_x, next_y, path);
}

int main() {
    init_grid();

    start_x = 0;
    start_y = 0;
    end_x = 99;
    end_y = 99;

    int path[2] = {0};
    int result = find_path(start_x, start_y, path);

    if (result == PATH_FOUND) {
        printf("Path found: (%d, %d) -> (%d, %d)\n", start_x, start_y, path[0], path[1]);
    } else {
        printf("Path not found\n");
    }

    return 0;
}