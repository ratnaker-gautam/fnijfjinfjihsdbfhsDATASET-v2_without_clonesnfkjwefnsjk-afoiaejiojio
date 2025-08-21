//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_MONSTERS 10
#define MAX_ITEMS 10

typedef struct {
    int x, y;
} Vector2;

typedef struct {
    char symbol;
    int color;
} Tile;

typedef struct {
    Vector2 position;
    int health;
} Entity;

typedef struct {
    Tile tile;
    int item;
} MapTile;

void generateMap(MapTile map[MAP_HEIGHT][MAP_WIDTH]) {
    int i, j;

    for (i = 0; i < MAP_HEIGHT; ++i) {
        for (j = 0; j < MAP_WIDTH; ++j) {
            map[i][j].tile.symbol = rand() % 2? '#' : '.';
            map[i][j].tile.color = rand() % 7;
            map[i][j].item = rand() % 2? -1 : 0;
        }
    }

    map[0][0].tile.symbol = '@';
    map[0][0].tile.color = 0;
}

void generateMonsters(Entity monsters[MAX_MONSTERS], int count) {
    int i;

    for (i = 0; i < count; ++i) {
        monsters[i].position.x = rand() % MAP_WIDTH;
        monsters[i].position.y = rand() % MAP_HEIGHT;
        monsters[i].health = rand() % 10 + 1;
    }
}

void generateItems(MapTile items[MAX_ITEMS]) {
    int i;

    for (i = 0; i < MAX_ITEMS; ++i) {
        items[i].item = rand() % 2? -1 : 0;
    }
}

int main() {
    srand(time(NULL));

    MapTile map[MAP_HEIGHT][MAP_WIDTH];
    Entity monsters[MAX_MONSTERS];
    MapTile items[MAX_ITEMS];

    generateMap(map);
    generateMonsters(monsters, MAX_MONSTERS);
    generateItems(items);

    return 0;
}