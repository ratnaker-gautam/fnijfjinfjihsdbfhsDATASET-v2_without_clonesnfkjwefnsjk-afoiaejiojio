//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 1000
#define MAX_ITEMS 50

typedef struct {
    char name[20];
    int value;
} Item;

typedef struct {
    char name[20];
    int x, y;
} Room;

void generate_rooms(Room rooms[MAX_ROOMS]) {
    srand(time(NULL));
    int room_count = 0;

    while (room_count < MAX_ROOMS) {
        int x = rand() % 100;
        int y = rand() % 100;

        if (x > y) {
            int temp = x;
            x = y;
            y = temp;
        }

        if (x < 0 || x > 99 || y < 0 || y > 99) {
            continue;
        }

        if (room_count > 0 &&!strcmp(rooms[room_count - 1].name, rooms[room_count].name)) {
            continue;
        }

        rooms[room_count].x = x;
        rooms[room_count].y = y;
        strcpy(rooms[room_count].name, "Room");
        room_count++;
    }
}

void generate_items(Item items[MAX_ITEMS]) {
    srand(time(NULL));
    int item_count = 0;

    while (item_count < MAX_ITEMS) {
        int value = rand() % 100;

        if (value < 25) {
            items[item_count].value = value;
            strcpy(items[item_count].name, "Sword");
        } else if (value < 50) {
            items[item_count].value = value;
            strcpy(items[item_count].name, "Shield");
        } else if (value < 75) {
            items[item_count].value = value;
            strcpy(items[item_count].name, "Helmet");
        } else {
            items[item_count].value = value;
            strcpy(items[item_count].name, "Potion");
        }

        item_count++;
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    Item items[MAX_ITEMS];

    generate_rooms(rooms);
    generate_items(items);

    printf("ROOMS:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: %s\n", i + 1, rooms[i].name);
    }

    printf("\nITEMS:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("Item %d: %s - Value: %d\n", i + 1, items[i].name, items[i].value);
    }

    return 0;
}