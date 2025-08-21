//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 10

typedef struct {
    int x;
    int y;
} Coordinate;

typedef struct {
    Coordinate start;
    Coordinate end;
} Path;

typedef struct {
    Path paths[MAX_SIZE];
    int size;
} PathList;

bool is_valid_move(int x, int y, int size) {
    return x >= 0 && x < size && y >= 0 && y < size;
}

bool is_obstacle(int x, int y, int size, int obstacles[][2], int num_obstacles) {
    for (int i = 0; i < num_obstacles; i++) {
        if (obstacles[i][0] == x && obstacles[i][1] == y) {
            return true;
        }
    }
    return false;
}

void add_to_path_list(PathList *path_list, Path path) {
    path_list->paths[path_list->size] = path;
    path_list->size++;
}

bool find_path_recursive(int x, int y, int size, int obstacles[][2], int num_obstacles, Path path, PathList *path_list) {
    if (x == path.end.x && y == path.end.y) {
        add_to_path_list(path_list, path);
        return true;
    }

    if (!is_valid_move(x, y, size) || is_obstacle(x, y, size, obstacles, num_obstacles)) {
        return false;
    }

    path.start.x = x;
    path.start.y = y;

    bool found_path = false;

    // Try moving up
    if (!found_path) {
        found_path = find_path_recursive(x, y - 1, size, obstacles, num_obstacles, path, path_list);
    }

    // Try moving right
    if (!found_path) {
        found_path = find_path_recursive(x + 1, y, size, obstacles, num_obstacles, path, path_list);
    }

    // Try moving down
    if (!found_path) {
        found_path = find_path_recursive(x, y + 1, size, obstacles, num_obstacles, path, path_list);
    }

    // Try moving left
    if (!found_path) {
        found_path = find_path_recursive(x - 1, y, size, obstacles, num_obstacles, path, path_list);
    }

    return found_path;
}

PathList find_all_paths(int size, int obstacles[][2], int num_obstacles, Path path) {
    PathList path_list;
    path_list.size = 0;

    find_path_recursive(path.start.x, path.start.y, size, obstacles, num_obstacles, path, &path_list);

    return path_list;
}

void print_path(Path path) {
    printf("(%d, %d) -> (%d, %d)\n", path.start.x, path.start.y, path.end.x, path.end.y);
}

void print_path_list(PathList path_list) {
    for (int i = 0; i < path_list.size; i++) {
        print_path(path_list.paths[i]);
    }
}

int main() {
    int size = 10;
    int obstacles[][2] = {
        {1, 2},
        {3, 4},
        {5, 6}
    };
    int num_obstacles = sizeof(obstacles) / sizeof(obstacles[0]);

    Path path;
    path.start.x = 0;
    path.start.y = 0;
    path.end.x = 9;
    path.end.y = 9;

    PathList path_list = find_all_paths(size, obstacles, num_obstacles, path);

    print_path_list(path_list);

    return 0;
}