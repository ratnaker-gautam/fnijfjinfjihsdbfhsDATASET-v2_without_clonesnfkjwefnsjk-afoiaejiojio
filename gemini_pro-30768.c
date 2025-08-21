//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct {
    int x, y;
} point_t;

typedef struct {
    point_t start, end;
} path_t;

static int manhattan(const point_t *a, const point_t *b) {
    return abs(a->x - b->x) + abs(a->y - b->y);
}

static int h(const path_t *path) {
    return manhattan(&path->end, &path->start);
}

static void print_path(const path_t *path) {
    printf("Path: (%d, %d) -> (%d, %d)\n", path->start.x, path->start.y, path->end.x, path->end.y);
}

static int max_f(const path_t *path, void *data) {
    (void)data;
    return h(path);
}

int main(void) {
    path_t paths[] = {
        {{0, 0}, {1, 0}},
        {{0, 0}, {0, 1}},
        {{0, 0}, {1, 1}},
        {{1, 0}, {1, 1}},
        {{1, 0}, {0, 1}},
        {{1, 0}, {0, 0}},
        {{0, 1}, {1, 1}},
        {{0, 1}, {0, 0}},
        {{1, 1}, {0, 0}},
        {{1, 1}, {0, 1}},
        {{1, 1}, {1, 0}},
    };

    for (size_t i = 0; i < sizeof(paths) / sizeof(paths[0]); i++) {
        print_path(&paths[i]);
        printf("Manhattan distance: %d\n", h(&paths[i]));
        printf("Maximum f-value: %d\n", max_f(&paths[i], NULL));
    }

    return 0;
}