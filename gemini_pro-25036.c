//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROOMS 10
#define MAX_DEVICES 10

// Define the structure of a room
typedef struct {
    char name[20];
    int num_devices;
    char devices[MAX_DEVICES][20];
} room;

// Define the structure of a device
typedef struct {
    char name[20];
    char type[20];
    int state; // 0 = off, 1 = on
} device;

// Define the structure of the smart home
typedef struct {
    int num_rooms;
    room rooms[MAX_ROOMS];
} smart_home;

// Create a new smart home
smart_home create_smart_home() {
    smart_home home;
    home.num_rooms = 0;
    return home;
}

// Add a room to the smart home
void add_room(smart_home *home, char *name) {
    strcpy(home->rooms[home->num_rooms].name, name);
    home->rooms[home->num_rooms].num_devices = 0;
    home->num_rooms++;
}

// Add a device to a room
void add_device(smart_home *home, char *room_name, char *device_name, char *device_type) {
    int i;
    for (i = 0; i < home->num_rooms; i++) {
        if (strcmp(home->rooms[i].name, room_name) == 0) {
            strcpy(home->rooms[i].devices[home->rooms[i].num_devices], device_name);
            strcpy(home->rooms[i].devices[home->rooms[i].num_devices++], device_type);
            break;
        }
    }
}

// Toggle the state of a device
void toggle_device(smart_home *home, char *room_name, char *device_name) {
    int i, j;
    for (i = 0; i < home->num_rooms; i++) {
        if (strcmp(home->rooms[i].name, room_name) == 0) {
            for (j = 0; j < home->rooms[i].num_devices; j++) {
                if (strcmp(home->rooms[i].devices[j], device_name) == 0) {
                    home->rooms[i].devices[j][2] ^= 1;
                    break;
                }
            }
            break;
        }
    }
}

// Print the state of the smart home
void print_smart_home(smart_home *home) {
    int i, j;
    for (i = 0; i < home->num_rooms; i++) {
        printf("Room: %s\n", home->rooms[i].name);
        for (j = 0; j < home->rooms[i].num_devices; j++) {
            printf("  Device: %s, Type: %s, State: %s\n", home->rooms[i].devices[j], home->rooms[i].devices[j+1], home->rooms[i].devices[j+2] == '0' ? "off" : "on");
            j++;
        }
    }
}

int main() {
    // Create a new smart home
    smart_home home = create_smart_home();

    // Add some rooms to the smart home
    add_room(&home, "Living Room");
    add_room(&home, "Bedroom");
    add_room(&home, "Kitchen");

    // Add some devices to the smart home
    add_device(&home, "Living Room", "TV", "TV");
    add_device(&home, "Living Room", "Lights", "Lights");
    add_device(&home, "Bedroom", "Fan", "Fan");
    add_device(&home, "Bedroom", "Lights", "Lights");
    add_device(&home, "Kitchen", "Microwave", "Microwave");
    add_device(&home, "Kitchen", "Oven", "Oven");

    // Toggle the state of some devices
    toggle_device(&home, "Living Room", "TV");
    toggle_device(&home, "Bedroom", "Lights");

    // Print the state of the smart home
    print_smart_home(&home);

    return 0;
}