//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_DEVICES 10

typedef struct {
    char name[20];
    bool state;
} device;

typedef struct {
    char name[20];
    int num_devices;
    device devices[MAX_DEVICES];
} room;

room rooms[MAX_ROOMS];

void print_room(room r) {
    printf("Room: %s\n", r.name);
    for (int i = 0; i < r.num_devices; i++) {
        printf("  Device: %s, State: %s\n", r.devices[i].name, r.devices[i].state ? "On" : "Off");
    }
}

void print_all_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].num_devices > 0) {
            print_room(rooms[i]);
        }
    }
}

void toggle_device(char *room_name, char *device_name) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (strcmp(rooms[i].name, room_name) == 0) {
            for (int j = 0; j < rooms[i].num_devices; j++) {
                if (strcmp(rooms[i].devices[j].name, device_name) == 0) {
                    rooms[i].devices[j].state = !rooms[i].devices[j].state;
                    printf("Toggled device %s in room %s.\n", device_name, room_name);
                    return;
                }
            }
        }
    }
    printf("Device not found.\n");
}

int main() {
    // Initialize rooms and devices
    strcpy(rooms[0].name, "Living Room");
    rooms[0].num_devices = 3;
    strcpy(rooms[0].devices[0].name, "TV");
    rooms[0].devices[0].state = true;
    strcpy(rooms[0].devices[1].name, "Lamp");
    rooms[0].devices[1].state = false;
    strcpy(rooms[0].devices[2].name, "Fan");
    rooms[0].devices[2].state = true;

    strcpy(rooms[1].name, "Bedroom");
    rooms[1].num_devices = 2;
    strcpy(rooms[1].devices[0].name, "Light");
    rooms[1].devices[0].state = true;
    strcpy(rooms[1].devices[1].name, "AC");
    rooms[1].devices[1].state = false;

    // Print all rooms
    print_all_rooms();

    // Toggle a device
    toggle_device("Living Room", "Lamp");

    // Print all rooms again
    print_all_rooms();

    return 0;
}