//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_ROOM_SIZE 10
#define MAX_MONSTERS 10
#define MAX_ITEMS 10

typedef struct {
    int x, y;
    char type;
    int treasure;
} Room;

typedef struct {
    int x, y;
    char type;
} Monster;

typedef struct {
    int x, y;
    char type;
} Item;

void generate_dungeon(Room rooms[MAX_ROOMS], int num_rooms) {
    int i;
    for (i = 0; i < num_rooms; i++) {
        rooms[i].x = rand() % MAX_ROOM_SIZE;
        rooms[i].y = rand() % MAX_ROOM_SIZE;
        rooms[i].type = rand() % 3;
        if (rooms[i].type == 0) {
            rooms[i].treasure = rand() % 10 + 1;
        }
    }
}

void generate_monsters(Monster monsters[MAX_MONSTERS], int num_monsters) {
    int i;
    for (i = 0; i < num_monsters; i++) {
        monsters[i].x = rand() % MAX_ROOM_SIZE;
        monsters[i].y = rand() % MAX_ROOM_SIZE;
        monsters[i].type = rand() % 3;
    }
}

void generate_items(Item items[MAX_ITEMS], int num_items) {
    int i;
    for (i = 0; i < num_items; i++) {
        items[i].x = rand() % MAX_ROOM_SIZE;
        items[i].y = rand() % MAX_ROOM_SIZE;
        items[i].type = rand() % 3;
    }
}

int main() {
    srand(time(NULL));

    Room rooms[MAX_ROOMS];
    Monster monsters[MAX_MONSTERS];
    Item items[MAX_ITEMS];

    int num_rooms = rand() % 20 + 10;
    int num_monsters = rand() % 10 + 1;
    int num_items = rand() % 10 + 1;

    generate_dungeon(rooms, num_rooms);
    generate_monsters(monsters, num_monsters);
    generate_items(items, num_items);

    return 0;
}