//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOMS 10
#define MAX_ROOM_NAME_LENGTH 50
#define MAX_ROOM_DESCRIPTION_LENGTH 200
#define MAX_ROOM_CONNECTIONS 4
#define MAX_ITEMS 20
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_DESCRIPTION_LENGTH 200

typedef struct {
    char name[MAX_ROOM_NAME_LENGTH];
    char description[MAX_ROOM_DESCRIPTION_LENGTH];
    int connections[MAX_ROOM_CONNECTIONS];
    int items[MAX_ITEMS];
} Room;

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    char description[MAX_ITEM_DESCRIPTION_LENGTH];
} Item;

Room rooms[ROOMS];
Item items[MAX_ITEMS];
int num_rooms = 0;
int num_items = 0;

void generate_room(int index) {
    rooms[index].name[0] = '\0';
    rooms[index].description[0] = '\0';
    rooms[index].connections[0] = -1;
    rooms[index].items[0] = -1;
    for (int i = 0; i < MAX_ROOM_CONNECTIONS; i++) {
        rooms[index].connections[i] = -1;
    }
    for (int i = 0; i < MAX_ITEMS; i++) {
        rooms[index].items[i] = -1;
    }
}

void generate_item(int index) {
    items[index].name[0] = '\0';
    items[index].description[0] = '\0';
}

void generate_haunted_house() {
    srand(time(NULL));
    for (int i = 0; i < ROOMS; i++) {
        generate_room(i);
    }
    for (int i = 0; i < MAX_ITEMS; i++) {
        generate_item(i);
    }
}

int main() {
    generate_haunted_house();
    return 0;
}