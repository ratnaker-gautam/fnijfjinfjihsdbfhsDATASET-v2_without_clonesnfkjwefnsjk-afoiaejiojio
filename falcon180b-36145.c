//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 64
#define MAX_COMMANDS 10
#define MAX_ROOMS 10
#define MAX_LIGHTS_PER_ROOM 10

typedef struct {
    char name[MAX_COMMAND_LENGTH];
    bool is_on;
} Light;

typedef struct {
    char name[MAX_COMMAND_LENGTH];
    Light lights[MAX_LIGHTS_PER_ROOM];
    int num_lights;
} Room;

typedef struct {
    char name[MAX_COMMAND_LENGTH];
    Room rooms[MAX_ROOMS];
    int num_rooms;
} House;

void add_room(House* house) {
    if (house->num_rooms >= MAX_ROOMS) {
        printf("Cannot add more rooms.\n");
        return;
    }

    char room_name[MAX_COMMAND_LENGTH];
    printf("Enter name of new room: ");
    scanf("%s", room_name);

    strcpy(house->rooms[house->num_rooms].name, room_name);
    house->num_rooms++;
}

void add_light(Room* room) {
    if (room->num_lights >= MAX_LIGHTS_PER_ROOM) {
        printf("Cannot add more lights to this room.\n");
        return;
    }

    char light_name[MAX_COMMAND_LENGTH];
    printf("Enter name of new light: ");
    scanf("%s", light_name);

    strcpy(room->lights[room->num_lights].name, light_name);
    room->num_lights++;
}

void turn_on_light(Light* light) {
    light->is_on = true;
    printf("%s turned on.\n", light->name);
}

void turn_off_light(Light* light) {
    light->is_on = false;
    printf("%s turned off.\n", light->name);
}

int main() {
    House house;
    strcpy(house.name, "My Smart Home");
    house.num_rooms = 0;

    Room living_room;
    strcpy(living_room.name, "Living Room");
    living_room.num_lights = 0;

    add_room(&house);
    strcpy(house.rooms[0].name, "Living Room");

    add_light(&living_room);
    strcpy(living_room.lights[0].name, "Ceiling Light");

    turn_on_light(&living_room.lights[0]);

    return 0;
}