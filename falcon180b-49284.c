//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 50
#define MAP_HEIGHT 20
#define MAX_MONSTERS 50
#define MAX_ITEMS 20

typedef struct {
    int x;
    int y;
    char symbol;
} tile_t;

typedef struct {
    int x;
    int y;
    char symbol;
    int health;
    int attack;
    int defense;
} monster_t;

typedef struct {
    int x;
    int y;
    char symbol;
    int value;
} item_t;

void generate_map(tile_t map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j].symbol = rand() % 2? '#' : '.';
        }
    }
}

void generate_monsters(monster_t monsters[MAX_MONSTERS], int count) {
    for (int i = 0; i < count; i++) {
        monsters[i].x = rand() % MAP_WIDTH;
        monsters[i].y = rand() % MAP_HEIGHT;
        monsters[i].symbol = 'M';
        monsters[i].health = rand() % 10 + 1;
        monsters[i].attack = rand() % 10 + 1;
        monsters[i].defense = rand() % 10 + 1;
    }
}

void generate_items(item_t items[MAX_ITEMS], int count) {
    for (int i = 0; i < count; i++) {
        items[i].x = rand() % MAP_WIDTH;
        items[i].y = rand() % MAP_HEIGHT;
        items[i].symbol = '$';
        items[i].value = rand() % 10 + 1;
    }
}

int main() {
    srand(time(NULL));

    tile_t map[MAP_HEIGHT][MAP_WIDTH];
    monster_t monsters[MAX_MONSTERS];
    item_t items[MAX_ITEMS];

    generate_map(map);
    generate_monsters(monsters, MAX_MONSTERS);
    generate_items(items, MAX_ITEMS);

    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j].symbol);
        }
        printf("\n");
    }

    return 0;
}