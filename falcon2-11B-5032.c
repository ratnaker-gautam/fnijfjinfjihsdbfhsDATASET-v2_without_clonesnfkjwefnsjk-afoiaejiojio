//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>

int grid[50][50];

void mark(int x, int y) {
    if (x >= 0 && x < 50 && y >= 0 && y < 50 && grid[x][y] == 0) {
        grid[x][y] = 1;
        mark(x + 1, y);
        mark(x - 1, y);
        mark(x, y + 1);
        mark(x, y - 1);
    }
}

int is_connected_to_right(int x, int y) {
    if (x >= 0 && x < 50 && y >= 0 && y < 50 && grid[x][y] == 1) {
        if (x < 50 && grid[x + 1][y] == 1) {
            return 1;
        }
    }
    return 0;
}

int is_connected_to_top(int x, int y) {
    if (x >= 0 && x < 50 && y >= 0 && y < 50 && grid[x][y] == 1) {
        if (y > 0 && grid[x][y - 1] == 1) {
            return 1;
        }
    }
    return 0;
}

int is_connected_to_bottom(int x, int y) {
    if (x >= 0 && x < 50 && y >= 0 && y < 50 && grid[x][y] == 1) {
        if (y < 49 && grid[x][y + 1] == 1) {
            return 1;
        }
    }
    return 0;
}

int is_connected_to_left(int x, int y) {
    if (x >= 0 && x < 50 && y >= 0 && y < 50 && grid[x][y] == 1) {
        if (x > 0 && grid[x - 1][y] == 1) {
            return 1;
        }
    }
    return 0;
}

int is_connected_to_any_direction(int x, int y) {
    if (x >= 0 && x < 50 && y >= 0 && y < 50 && grid[x][y] == 1) {
        if (is_connected_to_right(x, y) || is_connected_to_top(x, y) || is_connected_to_bottom(x, y) || is_connected_to_left(x, y)) {
            return 1;
        }
    }
    return 0;
}

void mark_connected_to_any_direction(int x, int y) {
    if (x >= 0 && x < 50 && y >= 0 && y < 50 && grid[x][y] == 0) {
        grid[x][y] = 1;
        mark_connected_to_any_direction(x + 1, y);
        mark_connected_to_any_direction(x - 1, y);
        mark_connected_to_any_direction(x, y + 1);
        mark_connected_to_any_direction(x, y - 1);
    }
}

void print_grid(void) {
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    mark_connected_to_any_direction(0, 0);
    print_grid();
    return 0;
}