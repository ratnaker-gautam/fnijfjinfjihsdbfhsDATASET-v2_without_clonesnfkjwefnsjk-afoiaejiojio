//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_ROOM_SIZE 10
#define MAX_ROOM_ITEMS 5
#define MAX_ROOM_ENEMIES 3

typedef struct {
    int x, y;
    int size;
    int items[MAX_ROOM_ITEMS];
    int enemies[MAX_ROOM_ENEMIES];
} Room;

int generate_room(Room* room) {
    int i;
    int count = 0;

    room->size = rand() % MAX_ROOM_SIZE + 1;

    for (i = 0; i < MAX_ROOM_ITEMS; i++) {
        if (rand() % 2 == 0) {
            room->items[i] = rand() % 10;
            count++;
        }
    }

    for (i = 0; i < MAX_ROOM_ENEMIES; i++) {
        if (rand() % 2 == 0) {
            room->enemies[i] = rand() % 10;
            count++;
        }
    }

    return count;
}

int generate_map(Room rooms[MAX_ROOMS]) {
    int i, j;
    int count = 0;

    for (i = 0; i < MAX_ROOMS; i++) {
        srand(time(NULL));
        rooms[i].x = rand() % 10;
        rooms[i].y = rand() % 10;

        if (generate_room(&rooms[i]) > 0) {
            count++;
        }
    }

    return count;
}

int main() {
    Room rooms[MAX_ROOMS];
    int num_rooms = generate_map(rooms);

    printf("You are in a dungeon with %d rooms.\n", num_rooms);

    return 0;
}