//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LINES 50
#define MAX_COORD 4

typedef struct {
    char name[50];
    int x;
    int y;
} Coord;

typedef struct {
    Coord coords[MAX_COORD];
    char name[MAX_LINES][50];
    int n;
} Map;

Map createMap() {
    Map map;
    int i;

    for (i = 0; i < MAX_COORD; i++) {
        map.coords[i].name[0] = '\0';
        map.coords[i].x = 0;
        map.coords[i].y = 0;
    }

    map.n = 0;
    return map;
}

void addCoord(Map *map, char *name, int x, int y) {
    Coord coord;

    strcpy(coord.name, name);
    coord.x = x;
    coord.y = y;

    map->coords[map->n] = coord;
    map->n++;
}

void printMap(Map *map) {
    int i;

    for (i = 0; i < map->n; i++) {
        printf("%s (%d, %d)\n", map->coords[i].name, map->coords[i].x, map->coords[i].y);
    }
}

int main() {
    Map map;

    map = createMap();
    addCoord(&map, "A", 0, 0);
    addCoord(&map, "B", 1, 0);
    addCoord(&map, "C", 0, 1);
    addCoord(&map, "D", 1, 1);

    printf("Map:\n");
    printMap(&map);

    return 0;
}