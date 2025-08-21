//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROOM_NAME_LENGTH 50
#define ITEM_NAME_LENGTH 30
#define MAX_ITEMS 5

typedef struct {
    char name[ITEM_NAME_LENGTH];
} Item;

typedef struct {
    char name[ROOM_NAME_LENGTH];
    Item* items[MAX_ITEMS];
    int itemCount;
} Room;

void initRoom(Room* room, const char* name) {
    strncpy(room->name, name, ROOM_NAME_LENGTH);
    room->itemCount = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        room->items[i] = NULL;
    }
}

void addItemToRoom(Room* room, const char* itemName) {
    if (room->itemCount < MAX_ITEMS) {
        Item* newItem = malloc(sizeof(Item));
        if (newItem == NULL) {
            printf("Memory allocation failed for new item!\n");
            return;
        }
        strncpy(newItem->name, itemName, ITEM_NAME_LENGTH);
        room->items[room->itemCount] = newItem;
        room->itemCount++;
    } else {
        printf("Room is full! Cannot add more items.\n");
    }
}

void listItemsInRoom(const Room* room) {
    printf("Items in the room '%s':\n", room->name);
    for (int i = 0; i < room->itemCount; i++) {
        if (room->items[i] != NULL) {
            printf("- %s\n", room->items[i]->name);
        }
    }
}

void freeRoom(Room* room) {
    for (int i = 0; i < room->itemCount; i++) {
        if (room->items[i] != NULL) {
            free(room->items[i]);
            room->items[i] = NULL;
        }
    }
}

void freeAllRooms(Room* rooms, int roomCount) {
    for (int i = 0; i < roomCount; i++) {
        freeRoom(&rooms[i]);
    }
}

int main() {
    int roomCount = 3;
    Room* rooms = malloc(sizeof(Room) * roomCount);
    if (rooms == NULL) {
        printf("Memory allocation failed for rooms!\n");
        return 1;
    }

    initRoom(&rooms[0], "Hall");
    initRoom(&rooms[1], "Kitchen");
    initRoom(&rooms[2], "Bedroom");

    addItemToRoom(&rooms[0], "Key");
    addItemToRoom(&rooms[0], "Map");
    addItemToRoom(&rooms[1], "Knife");
    addItemToRoom(&rooms[2], "Pillow");
    addItemToRoom(&rooms[1], "Fork");

    for (int i = 0; i < roomCount; i++) {
        listItemsInRoom(&rooms[i]);
    }

    freeAllRooms(rooms, roomCount);
    free(rooms);
    return 0;
}