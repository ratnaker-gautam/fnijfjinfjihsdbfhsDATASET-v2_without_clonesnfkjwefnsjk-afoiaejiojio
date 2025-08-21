//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#define MAX_DEVICES 100
#define MAX_ROOMS 10

typedef struct {
    char name[32];
    bool is_on;
    uint8_t type; // 0: light, 1: fan, 2: thermostat
    uint8_t room;
} device_t;

typedef struct {
    char name[32];
    uint8_t num_devices;
    device_t* devices[MAX_DEVICES];
} room_t;

device_t devices[MAX_DEVICES];
room_t rooms[MAX_ROOMS];

void init_system() {
    // Initialize the list of devices
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].is_on = false;
    }

    // Initialize the list of rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].num_devices = 0;
    }
}

void add_device(char* name, uint8_t type, uint8_t room) {
    // Find the first available device slot
    int i;
    for (i = 0; i < MAX_DEVICES; i++) {
        if (!devices[i].is_on) {
            break;
        }
    }

    // If no slots are available, return an error
    if (i == MAX_DEVICES) {
        printf("Error: No more devices can be added\n");
        return;
    }

    // Add the device to the list of devices
    strcpy(devices[i].name, name);
    devices[i].type = type;
    devices[i].room = room;
    devices[i].is_on = false;

    // Add the device to the list of devices in the room
    rooms[room].devices[rooms[room].num_devices++] = &devices[i];
}

void remove_device(char* name) {
    // Find the device by name
    int i;
    for (i = 0; i < MAX_DEVICES; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            break;
        }
    }

    // If the device was not found, return an error
    if (i == MAX_DEVICES) {
        printf("Error: Device not found\n");
        return;
    }

    // Remove the device from the list of devices
    for (int j = i; j < MAX_DEVICES - 1; j++) {
        devices[j] = devices[j + 1];
    }

    // Remove the device from the list of devices in the room
    for (int j = 0; j < MAX_ROOMS; j++) {
        for (int k = 0; k < rooms[j].num_devices; k++) {
            if (rooms[j].devices[k] == &devices[i]) {
                for (int l = k; l < rooms[j].num_devices - 1; l++) {
                    rooms[j].devices[l] = rooms[j].devices[l + 1];
                }
                rooms[j].num_devices--;
                break;
            }
        }
    }
}

void turn_on_device(char* name) {
    // Find the device by name
    int i;
    for (i = 0; i < MAX_DEVICES; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            break;
        }
    }

    // If the device was not found, return an error
    if (i == MAX_DEVICES) {
        printf("Error: Device not found\n");
        return;
    }

    // Turn on the device
    devices[i].is_on = true;
}

void turn_off_device(char* name) {
    // Find the device by name
    int i;
    for (i = 0; i < MAX_DEVICES; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            break;
        }
    }

    // If the device was not found, return an error
    if (i == MAX_DEVICES) {
        printf("Error: Device not found\n");
        return;
    }

    // Turn off the device
    devices[i].is_on = false;
}

void print_devices() {
    // Print the list of devices
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].is_on) {
            printf("Device %s is on\n", devices[i].name);
        } else {
            printf("Device %s is off\n", devices[i].name);
        }
    }
}

void print_rooms() {
    // Print the list of rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %s has %d devices:\n", rooms[i].name, rooms[i].num_devices);
        for (int j = 0; j < rooms[i].num_devices; j++) {
            printf("\t- %s\n", rooms[i].devices[j]->name);
        }
    }
}

int main() {
    // Initialize the smart home system
    init_system();

    // Add some devices to the system
    add_device("Living Room Light", 0, 0);
    add_device("Kitchen Light", 0, 1);
    add_device("Bedroom Fan", 1, 2);
    add_device("Thermostat", 2, 3);

    // Turn on some devices
    turn_on_device("Living Room Light");
    turn_on_device("Bedroom Fan");

    // Print the list of devices and rooms
    print_devices();
    print_rooms();

    return 0;
}