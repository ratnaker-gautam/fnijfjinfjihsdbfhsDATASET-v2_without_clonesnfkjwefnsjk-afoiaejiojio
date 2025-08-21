//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_ROOM_SIZE 10
#define MAX_ITEMS 10

struct Room {
    int x, y;
    int size;
    int items[MAX_ITEMS];
};

void generate_room(struct Room *room) {
    room->size = rand() % MAX_ROOM_SIZE + 1;
    room->x = rand() % MAX_ROOM_SIZE;
    room->y = rand() % MAX_ROOM_SIZE;
    for (int i = 0; i < room->size; i++) {
        room->items[i] = rand() % MAX_ITEMS;
    }
}

int main() {
    srand(time(NULL));

    struct Room rooms[MAX_ROOMS];
    int num_rooms = 0;

    while (num_rooms < MAX_ROOMS) {
        int x, y;
        do {
            x = rand() % MAX_ROOM_SIZE;
            y = rand() % MAX_ROOM_SIZE;
        } while (find_room(rooms, num_rooms, x, y)!= -1);

        struct Room *room = &rooms[num_rooms];
        room->x = x;
        room->y = y;
        generate_room(room);
        num_rooms++;
    }

    for (int i = 0; i < num_rooms; i++) {
        printf("Room %d: (%d, %d)\n", i, rooms[i].x, rooms[i].y);
        for (int j = 0; j < rooms[i].size; j++) {
            printf("\tItem %d\n", rooms[i].items[j]);
        }
    }

    return 0;
}

int find_room(struct Room rooms[], int num_rooms, int x, int y) {
    for (int i = 0; i < num_rooms; i++) {
        if (rooms[i].x == x && rooms[i].y == y) {
            return i;
        }
    }
    return -1;
}