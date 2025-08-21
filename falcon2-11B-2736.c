//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    char *room;
    bool is_on;
} Room;

typedef struct {
    char *name;
    Room rooms[5];
} House;

void print_house(House *house) {
    printf("House: %s\n", house->name);
    for (int i = 0; i < 5; i++) {
        printf("Room %d: %s, %s\n", i + 1, house->rooms[i].room, house->rooms[i].is_on? "on" : "off");
    }
}

bool turn_on_room(House *house, int room_index) {
    if (room_index > 4) {
        return false;
    }
    printf("Turning on room %d...\n", room_index + 1);
    house->rooms[room_index].is_on = true;
    return turn_on_room(house, room_index + 1);
}

bool turn_off_room(House *house, int room_index) {
    if (room_index > 4) {
        return false;
    }
    printf("Turning off room %d...\n", room_index + 1);
    house->rooms[room_index].is_on = false;
    return turn_off_room(house, room_index + 1);
}

int main() {
    House house = { "Smart Home", { { "Living Room", false }, { "Bedroom", false }, { "Kitchen", false }, { "Bathroom", false }, { "Home Office", false } } };

    print_house(&house);

    turn_on_room(&house, 0);
    turn_off_room(&house, 1);
    turn_on_room(&house, 2);
    turn_off_room(&house, 3);
    turn_on_room(&house, 4);

    print_house(&house);

    return 0;
}