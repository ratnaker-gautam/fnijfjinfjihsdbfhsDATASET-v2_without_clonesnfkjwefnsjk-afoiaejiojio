//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 50
#define MAX_ROOM_SIZE 10
#define MAX_ITEMS 20
#define MAX_ENEMIES 10

typedef struct {
    int x, y;
    char symbol;
} Room;

typedef struct {
    char name[20];
    int value;
} Item;

typedef struct {
    char name[20];
    int health;
    int attack;
} Enemy;

void generate_map(Room *rooms) {
    int i, j, count = 0;
    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].x = rand() % MAX_ROOM_SIZE;
        rooms[i].y = rand() % MAX_ROOM_SIZE;
        rooms[i].symbol = '.';
    }
}

void generate_items(Item *items) {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].value = rand() % 100;
    }
}

void generate_enemies(Enemy *enemies) {
    int i;
    for (i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].name[0] = '\0';
        enemies[i].health = rand() % 50;
        enemies[i].attack = rand() % 10;
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    Item items[MAX_ITEMS];
    Enemy enemies[MAX_ENEMIES];

    generate_map(rooms);
    generate_items(items);
    generate_enemies(enemies);

    return 0;
}