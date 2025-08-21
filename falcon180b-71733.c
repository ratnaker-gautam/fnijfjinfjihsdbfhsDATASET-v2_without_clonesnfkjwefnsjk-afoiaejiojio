//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_ENEMIES 100
#define MAX_ITEMS 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char symbol;
    int color;
} Cell;

typedef struct {
    Cell wall;
    Cell floor;
} Tile;

typedef struct {
    Point position;
    Tile tile;
} Room;

typedef struct {
    Point position;
    char symbol;
    int health;
} Enemy;

typedef struct {
    Point position;
    char symbol;
    int value;
} Item;

void generate_dungeon(Room rooms[MAX_ROOMS], int num_rooms) {
    srand(time(NULL));

    for (int i = 0; i < num_rooms; i++) {
        rooms[i].position.x = rand() % 21;
        rooms[i].position.y = rand() % 11;

        rooms[i].tile.wall.symbol = '#';
        rooms[i].tile.wall.color = 0;

        rooms[i].tile.floor.symbol = '.';
        rooms[i].tile.floor.color = 0;
    }
}

void generate_enemies(Enemy enemies[MAX_ENEMIES], int num_enemies) {
    for (int i = 0; i < num_enemies; i++) {
        enemies[i].position.x = rand() % 21;
        enemies[i].position.y = rand() % 11;

        enemies[i].symbol = 'E';
        enemies[i].health = rand() % 10 + 1;
    }
}

void generate_items(Item items[MAX_ITEMS], int num_items) {
    for (int i = 0; i < num_items; i++) {
        items[i].position.x = rand() % 21;
        items[i].position.y = rand() % 11;

        items[i].symbol = '$';
        items[i].value = rand() % 10 + 1;
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    Enemy enemies[MAX_ENEMIES];
    Item items[MAX_ITEMS];

    int num_rooms = 10;
    int num_enemies = 5;
    int num_items = 3;

    generate_dungeon(rooms, num_rooms);
    generate_enemies(enemies, num_enemies);
    generate_items(items, num_items);

    return 0;
}