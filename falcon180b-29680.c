//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_ROOM_SIZE 10
#define MAX_ROOM_ITEMS 10
#define MAX_ITEMS 50

struct Room {
    int x, y;
    int size;
    char items[MAX_ROOM_ITEMS];
};

struct Item {
    char name[20];
    int value;
};

void generate_room(struct Room *room) {
    room->x = rand() % MAX_ROOMS;
    room->y = rand() % MAX_ROOMS;
    room->size = rand() % MAX_ROOM_SIZE + 1;
}

void generate_items(struct Room *room) {
    int i = 0;
    while (i < MAX_ROOM_ITEMS && room->size > 0) {
        struct Item item;
        strcpy(item.name, "Item ");
        sprintf(&item.name[5], "%d", i + 1);
        item.value = rand() % MAX_ITEMS;
        strcpy(room->items[i], item.name);
        room->size--;
        i++;
    }
}

void generate_maze(struct Room rooms[MAX_ROOMS]) {
    int i, j;
    for (i = 0; i < MAX_ROOMS; i++) {
        generate_room(&rooms[i]);
    }
    for (i = 0; i < MAX_ROOMS; i++) {
        for (j = 0; j < MAX_ROOMS; j++) {
            if (i!= j && rand() % 2) {
                struct Room *room1 = &rooms[i];
                struct Room *room2 = &rooms[j];
                if (room1->x < room2->x) {
                    room1->x++;
                } else {
                    room2->x++;
                }
                if (room1->y < room2->y) {
                    room1->y++;
                } else {
                    room2->y++;
                }
            }
        }
    }
}

void print_maze(struct Room rooms[MAX_ROOMS]) {
    int i, j;
    for (i = 0; i < MAX_ROOMS; i++) {
        printf("%d ", i);
        for (j = 0; j < MAX_ROOMS; j++) {
            if (rooms[i].x == j && rooms[i].y == i) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    struct Room rooms[MAX_ROOMS];
    generate_maze(rooms);
    print_maze(rooms);
    return 0;
}