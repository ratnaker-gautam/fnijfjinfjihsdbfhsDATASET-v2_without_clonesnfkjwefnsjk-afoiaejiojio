//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define P 0.5
#define MAX_ATTEMPTS 10000
#define MAX_PATHS 1000

typedef struct {
    int x;
    int y;
} Point;

int grid[GRID_SIZE][GRID_SIZE];
int paths[MAX_PATHS][2];
int num_paths = 0;

void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void open_site(int x, int y) {
    if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && grid[x][y] == 0) {
        grid[x][y] = 1;
    }
}

int is_open(int x, int y) {
    return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && grid[x][y] == 1;
}

Point get_random_point() {
    Point point;
    point.x = rand() % GRID_SIZE;
    point.y = rand() % GRID_SIZE;
    return point;
}

int is_path_valid(Point start, Point end) {
    if (start.x == end.x && start.y == end.y) {
        return 1;
    }

    if (!is_open(start.x, start.y)) {
        return 0;
    }

    for (int i = 0; i < num_paths; i++) {
        if (paths[i][0] == start.x && paths[i][1] == start.y) {
            return 0;
        }
    }

    return 1;
}

int find_path(Point start, Point end) {
    if (!is_path_valid(start, end)) {
        return 0;
    }

    paths[num_paths][0] = start.x;
    paths[num_paths][1] = start.y;
    num_paths++;

    if (start.x == end.x && start.y == end.y) {
        return 1;
    }

    if (find_path((Point){start.x + 1, start.y}, end)) {
        return 1;
    }

    if (find_path((Point){start.x - 1, start.y}, end)) {
        return 1;
    }

    if (find_path((Point){start.x, start.y + 1}, end)) {
        return 1;
    }

    if (find_path((Point){start.x, start.y - 1}, end)) {
        return 1;
    }

    num_paths--;
    return 0;
}

int main() {
    srand(time(NULL));

    initialize_grid();

    for (int i = 0; i < GRID_SIZE * GRID_SIZE * P; i++) {
        Point point = get_random_point();
        open_site(point.x, point.y);
    }

    Point start = get_random_point();
    Point end = get_random_point();

    int attempts = 0;
    while (attempts < MAX_ATTEMPTS && !find_path(start, end)) {
        attempts++;
    }

    if (attempts < MAX_ATTEMPTS) {
        printf("Found a path from (%d, %d) to (%d, %d) in %d attempts.\n", start.x, start.y, end.x, end.y, attempts);
    } else {
        printf("No path found after %d attempts.\n", MAX_ATTEMPTS);
    }

    return 0;
}