//Code Llama-13B DATASET v1.0 Category: Pathfinding algorithms ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

#define MAP_SIZE 20
#define PATH_LENGTH 50

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position start;
    Position goal;
    Position path[PATH_LENGTH];
    int path_length;
} Path;

void generate_map(char map[MAP_SIZE][MAP_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            map[i][j] = rand() % 2;
        }
    }
}

void generate_path(Path *path, char map[MAP_SIZE][MAP_SIZE]) {
    Position current = path->start;
    Position next = path->goal;
    path->path[0] = current;
    path->path_length = 1;
    while (current.x != next.x || current.y != next.y) {
        int dx = next.x - current.x;
        int dy = next.y - current.y;
        if (dx == 0) {
            if (dy > 0) {
                current.y++;
            } else {
                current.y--;
            }
        } else if (dy == 0) {
            if (dx > 0) {
                current.x++;
            } else {
                current.x--;
            }
        } else {
            int step = sqrt(dx * dx + dy * dy);
            current.x += dx / step;
            current.y += dy / step;
        }
        path->path[path->path_length] = current;
        path->path_length++;
    }
}

void print_map(char map[MAP_SIZE][MAP_SIZE]) {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
}

void print_path(Path *path) {
    for (int i = 0; i < path->path_length; i++) {
        printf("(%d, %d) ", path->path[i].x, path->path[i].y);
    }
    printf("\n");
}

int main() {
    char map[MAP_SIZE][MAP_SIZE];
    generate_map(map);
    print_map(map);

    Path path;
    path.start.x = 5;
    path.start.y = 5;
    path.goal.x = 15;
    path.goal.y = 15;
    generate_path(&path, map);
    print_path(&path);

    return 0;
}