//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_HALLWAY_LENGTH 50
#define MAX_ROOM_SIZE 30

typedef struct {
    char name[30];
    int x_coord;
    int y_coord;
    char direction[5];
} Room;

typedef struct {
    char name[30];
    Room *rooms[MAX_ROOMS];
    int num_rooms;
} House;

House create_house() {
    House house;
    memset(&house, 0, sizeof(house));
    return house;
}

void add_room(House *house, char *name, int x, int y) {
    Room room;
    memset(&room, 0, sizeof(room));
    strcpy(room.name, name);
    room.x_coord = x;
    room.y_coord = y;
    strcpy(room.direction, "NORTH");
    house->rooms[house->num_rooms++] = &room;
}

void print_house(House *house) {
    printf("House:\n");
    for (int i = 0; i < house->num_rooms; i++) {
        Room *room = house->rooms[i];
        printf("Room %d: %s\n", i, room->name);
        printf("Coordinates: (%d, %d)\n", room->x_coord, room->y_coord);
        printf("Direction: %s\n", room->direction);
        printf("\n");
    }
}

int main() {
    House house = create_house();
    add_room(&house, "Living Room", 0, 0);
    add_room(&house, "Kitchen", 0, 1);
    add_room(&house, "Bedroom", 1, 0);
    add_room(&house, "Bathroom", 1, 1);
    add_room(&house, "Hallway", 0, 1);

    print_house(&house);

    return 0;
}