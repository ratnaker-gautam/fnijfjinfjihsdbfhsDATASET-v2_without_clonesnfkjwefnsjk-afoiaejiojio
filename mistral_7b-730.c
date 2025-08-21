//MISTRAL-7B DATASET v1.0 Category: Haunted House Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROOM_COUNT 5

typedef struct {
    char name[50];
    int scare_level;
    int is_haunted;
} Room;

typedef struct {
    Room rooms[ROOM_COUNT];
    int current_room;
} House;

void print_room_info(Room room) {
    printf("Room %s: Scare level - %d, Haunted - %s\n", room.name, room.scare_level,
           room.is_haunted ? "Yes" : "No");
}

void next_room(House* house) {
    int next_room = house->current_room + 1;
    if (next_room >= ROOM_COUNT) {
        next_room = 0;
    }
    house->current_room = next_room;
}

void enter_room(House* house) {
    printf("Entering room %s...\n", house->rooms[house->current_room].name);
    print_room_info(house->rooms[house->current_room]);
}

void haunted_house_simulator(House* house) {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        enter_room(house);
        house->rooms[house->current_room].is_haunted = rand() % 2;
        printf("Room %s is now %shaunted%s.\n", house->rooms[house->current_room].name,
               house->rooms[house->current_room].is_haunted ? "" : "not ",
               house->rooms[house->current_room].is_haunted ? "" : " yet ");
        next_room(house);
    }
}

int main() {
    House house;
    strcpy(house.rooms[0].name, "Entrance Hall");
    strcpy(house.rooms[1].name, "Drawing Room");
    strcpy(house.rooms[2].name, "Dining Room");
    strcpy(house.rooms[3].name, "Library");
    strcpy(house.rooms[4].name, "Bedroom");

    for (int i = 0; i < ROOM_COUNT; i++) {
        house.rooms[i].scare_level = rand() % 10 + 1;
        house.rooms[i].is_haunted = rand() % 2;
    }

    house.current_room = 0;

    printf("Welcome to the Haunted House Simulator!\n");
    haunted_house_simulator(&house);

    return 0;
}