//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int is_on;
} Device;

Device smart_devices[MAX_DEVICES];
int device_count = 0;

// Function to initialize a device
void init_device(const char* name) {
    if (device_count >= MAX_DEVICES) {
        printf("Error: Device limit reached!\n");
        return;
    }
    strncpy(smart_devices[device_count].name, name, NAME_LENGTH);
    smart_devices[device_count].is_on = 0; // Initially off
    device_count++;
    printf("Device '%s' initialized.\n", name);
}

// Function to turn on a device
void turn_on_device(const char* name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(smart_devices[i].name, name) == 0) {
            smart_devices[i].is_on = 1;
            printf("Device '%s' is now ON.\n", name);
            return;
        }
    }
    printf("Error: Device '%s' not found.\n", name);
}

// Function to turn off a device
void turn_off_device(const char* name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(smart_devices[i].name, name) == 0) {
            smart_devices[i].is_on = 0;
            printf("Device '%s' is now OFF.\n", name);
            return;
        }
    }
    printf("Error: Device '%s' not found.\n", name);
}

// Function to toggle the state of a device
void toggle_device(const char* name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(smart_devices[i].name, name) == 0) {
            smart_devices[i].is_on = !smart_devices[i].is_on;
            printf("Device '%s' is now %s.\n", name, smart_devices[i].is_on ? "ON" : "OFF");
            return;
        }
    }
    printf("Error: Device '%s' not found.\n", name);
}

// Function to show the status of all devices
void show_device_statuses() {
    printf("\n----- Smart Home Device Status -----\n");
    for (int i = 0; i < device_count; i++) {
        printf("Device: %s | Status: %s\n", smart_devices[i].name, smart_devices[i].is_on ? "ON" : "OFF");
    }
    printf("-------------------------------------\n");
}

// Function to simulate a time-based event
void time_based_event() {
    int hour = 0;
    while (hour < 24) {
        printf("Simulating time: %02d:00\n", hour);
        if (hour == 6) {
            turn_on_device("Living Room Lights");
        }
        if (hour == 22) {
            turn_off_device("Living Room Lights");
        }
        hour++;
        sleep(1); // Simulate time passing (1 second for each hour)
    }
}

// Main function
int main() {
    init_device("Living Room Lights");
    init_device("Kitchen Lights");
    init_device("Bedroom Lights");
    init_device("Thermostat");

    turn_on_device("Kitchen Lights");
    toggle_device("Thermostat");
    show_device_statuses();

    printf("\nStarting time-based simulation...\n");
    time_based_event();

    show_device_statuses();
    return 0;
}