//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ROOMS 10

typedef struct {
    char name[32];
    bool lights_on;
    bool fan_on;
    bool ac_on;
} room;

room rooms[MAX_ROOMS];
int num_rooms = 0;

void add_room(char *name) {
    if (num_rooms >= MAX_ROOMS) {
        printf("Error: Maximum number of rooms reached.\n");
        return;
    }

    strcpy(rooms[num_rooms].name, name);
    rooms[num_rooms].lights_on = false;
    rooms[num_rooms].fan_on = false;
    rooms[num_rooms].ac_on = false;

    num_rooms++;
}

void print_room(int room_index) {
    if (room_index >= num_rooms) {
        printf("Error: Invalid room index.\n");
        return;
    }

    room *room = &rooms[room_index];

    printf("Room: %s\n", room->name);
    printf("Lights: %s\n", room->lights_on ? "On" : "Off");
    printf("Fan: %s\n", room->fan_on ? "On" : "Off");
    printf("AC: %s\n", room->ac_on ? "On" : "Off");
}

void toggle_lights(int room_index) {
    if (room_index >= num_rooms) {
        printf("Error: Invalid room index.\n");
        return;
    }

    room *room = &rooms[room_index];

    room->lights_on = !room->lights_on;
}

void toggle_fan(int room_index) {
    if (room_index >= num_rooms) {
        printf("Error: Invalid room index.\n");
        return;
    }

    room *room = &rooms[room_index];

    room->fan_on = !room->fan_on;
}

void toggle_ac(int room_index) {
    if (room_index >= num_rooms) {
        printf("Error: Invalid room index.\n");
        return;
    }

    room *room = &rooms[room_index];

    room->ac_on = !room->ac_on;
}

int main() {
    // Add some rooms to the home
    add_room("Living Room");
    add_room("Kitchen");
    add_room("Bedroom");

    // Print the current state of the rooms
    for (int i = 0; i < num_rooms; i++) {
        print_room(i);
        printf("\n");
    }

    // Toggle the lights in the living room
    toggle_lights(0);

    // Toggle the fan in the kitchen
    toggle_fan(1);

    // Toggle the AC in the bedroom
    toggle_ac(2);

    // Print the updated state of the rooms
    for (int i = 0; i < num_rooms; i++) {
        print_room(i);
        printf("\n");
    }

    return 0;
}