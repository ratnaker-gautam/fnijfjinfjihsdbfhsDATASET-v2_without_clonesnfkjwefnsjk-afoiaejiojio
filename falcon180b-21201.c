//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_ROOM_SIZE 10
#define MAX_MONSTERS 100
#define MAX_ITEMS 100

typedef struct {
    int x, y;
    char type;
} Room;

typedef struct {
    int x, y;
    char type;
} Monster;

typedef struct {
    int x, y;
    char type;
} Item;

void generate_room(Room *room) {
    room->x = rand() % MAX_ROOM_SIZE;
    room->y = rand() % MAX_ROOM_SIZE;
    room->type = rand() % 3; // 0 = empty, 1 = monster, 2 = item
}

void generate_monster(Monster *monster) {
    monster->x = rand() % MAX_ROOM_SIZE;
    monster->y = rand() % MAX_ROOM_SIZE;
    monster->type = rand() % 3; // 0 = goblin, 1 = orc, 2 = dragon
}

void generate_item(Item *item) {
    item->x = rand() % MAX_ROOM_SIZE;
    item->y = rand() % MAX_ROOM_SIZE;
    item->type = rand() % 3; // 0 = sword, 1 = shield, 2 = potion
}

int main() {
    srand(time(NULL));

    Room rooms[MAX_ROOMS];
    Monster monsters[MAX_MONSTERS];
    Item items[MAX_ITEMS];

    int num_rooms = 0, num_monsters = 0, num_items = 0;

    for (int i = 0; i < MAX_ROOMS; i++) {
        generate_room(&rooms[i]);
        num_rooms++;
    }

    for (int i = 0; i < MAX_MONSTERS; i++) {
        generate_monster(&monsters[i]);
        num_monsters++;
    }

    for (int i = 0; i < MAX_ITEMS; i++) {
        generate_item(&items[i]);
        num_items++;
    }

    printf("Number of rooms: %d\n", num_rooms);
    printf("Number of monsters: %d\n", num_monsters);
    printf("Number of items: %d\n", num_items);

    return 0;
}