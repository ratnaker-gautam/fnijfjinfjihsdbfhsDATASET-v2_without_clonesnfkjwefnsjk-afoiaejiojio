//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 30

typedef enum {
    LIGHT,
    THERMOSTAT,
    DOOR_LOCK,
    CAMERA
} DeviceType;

typedef struct {
    char name[NAME_LENGTH];
    DeviceType type;
    int status; // 0 for off, 1 for on
} SmartDevice;

typedef struct {
    SmartDevice devices[MAX_DEVICES];
    int device_count;
} SmartHome;

void initializeHome(SmartHome* home) {
    home->device_count = 0;
}

void addDevice(SmartHome* home, const char* name, DeviceType type) {
    if (home->device_count < MAX_DEVICES) {
        strncpy(home->devices[home->device_count].name, name, NAME_LENGTH);
        home->devices[home->device_count].type = type;
        home->devices[home->device_count].status = 0; // Initially off
        home->device_count++;
        printf("Added device: %s\n", name);
    } else {
        printf("Device limit reached!\n");
    }
}

void toggleDevice(SmartHome* home, const char* name) {
    for (int i = 0; i < home->device_count; i++) {
        if (strncmp(home->devices[i].name, name, NAME_LENGTH) == 0) {
            home->devices[i].status = !home->devices[i].status;
            printf("%s is now %s\n", name, home->devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found!\n", name);
}

void displayDevices(SmartHome* home) {
    printf("\nSmart Home Devices:\n");
    for (int i = 0; i < home->device_count; i++) {
        const char* type_str;
        switch (home->devices[i].type) {
            case LIGHT: type_str = "Light"; break;
            case THERMOSTAT: type_str = "Thermostat"; break;
            case DOOR_LOCK: type_str = "Door Lock"; break;
            case CAMERA: type_str = "Camera"; break;
            default: type_str = "Unknown"; break;
        }
        printf("Device %d: %s (%s) - Status: %s\n", i + 1,
               home->devices[i].name, type_str,
               home->devices[i].status ? "ON" : "OFF");
    }
}

void triggerMorningRoutine(SmartHome* home) {
    printf("Triggering morning routine...\n");
    toggleDevice(home, "Living Room Light");
    toggleDevice(home, "Thermostat");
    toggleDevice(home, "Coffee Maker");
}

void triggerNightRoutine(SmartHome* home) {
    printf("Triggering night routine...\n");
    toggleDevice(home, "Living Room Light");
    toggleDevice(home, "Door Lock");
    toggleDevice(home, "Camera");
}

void timeBasedRoutine(SmartHome* home) {
    time_t t;
    time(&t);
    struct tm* local_time = localtime(&t);

    if (local_time->tm_hour == 7 && local_time->tm_min == 0) { // 7:00 AM
        triggerMorningRoutine(home);
    } else if (local_time->tm_hour == 22 && local_time->tm_min == 0) { // 10:00 PM
        triggerNightRoutine(home);
    }
}

int main() {
    SmartHome myHome;
    initializeHome(&myHome);

    addDevice(&myHome, "Living Room Light", LIGHT);
    addDevice(&myHome, "Kitchen Light", LIGHT);
    addDevice(&myHome, "Thermostat", THERMOSTAT);
    addDevice(&myHome, "Front Door Lock", DOOR_LOCK);
    addDevice(&myHome, "Security Camera", CAMERA);
    addDevice(&myHome, "Bedroom Light", LIGHT);
    addDevice(&myHome, "Coffee Maker", LIGHT);

    displayDevices(&myHome);

    // Simulate real-time operation
    for (int i = 0; i < 10; i++) {
        timeBasedRoutine(&myHome);
        sleep(60); // Check every minute
    }

    return 0;
}