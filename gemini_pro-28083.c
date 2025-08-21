//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point start;
    Point end;
} Path;

typedef struct {
    int width, height;
    char map[MAP_SIZE][MAP_SIZE];
} Map;

Map map;
Path path;

void initMap() {
    for (int i = 0; i < map.width; i++) {
        for (int j = 0; j < map.height; j++) {
            map.map[i][j] = '.';
        }
    }

    map.map[path.start.x][path.start.y] = 'S';
    map.map[path.end.x][path.end.y] = 'E';
}

void printMap() {
    for (int i = 0; i < map.width; i++) {
        for (int j = 0; j < map.height; j++) {
            printf("%c", map.map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    map.width = MAP_SIZE;
    map.height = MAP_SIZE;

    path.start.x = 0;
    path.start.y = 0;
    path.end.x = MAP_SIZE - 1;
    path.end.y = MAP_SIZE - 1;

    initMap();
    printMap();

    return 0;
}