//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 50

typedef enum {
    OFF,
    ON
} DeviceStatus;

typedef struct {
    char name[MAX_NAME_LENGTH];
    DeviceStatus status;
} SmartDevice;

typedef struct {
    SmartDevice devices[MAX_DEVICES];
    int deviceCount;
} SmartHome;

void initializeSmartHome(SmartHome *home) {
    home->deviceCount = 0;
}

void addDevice(SmartHome *home, const char *name) {
    if (home->deviceCount < MAX_DEVICES) {
        strncpy(home->devices[home->deviceCount].name, name, MAX_NAME_LENGTH);
        home->devices[home->deviceCount].status = OFF;
        home->deviceCount++;
        printf("Device '%s' added.\n", name);
    } else {
        printf("Cannot add device. Maximum limit reached.\n");
    }
}

void removeDevice(SmartHome *home, const char *name) {
    for (int i = 0; i < home->deviceCount; i++) {
        if (strcmp(home->devices[i].name, name) == 0) {
            home->devices[i] = home->devices[--home->deviceCount];  // Remove and shift
            printf("Device '%s' removed.\n", name);
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void switchDevice(SmartHome *home, const char *name) {
    for (int i = 0; i < home->deviceCount; i++) {
        if (strcmp(home->devices[i].name, name) == 0) {
            home->devices[i].status = (home->devices[i].status == OFF) ? ON : OFF;
            printf("Device '%s' is now %s.\n", name, home->devices[i].status == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void listDevices(SmartHome *home) {
    printf("Devices in the smart home:\n");
    for (int i = 0; i < home->deviceCount; i++) {
        printf("  %s: %s\n", home->devices[i].name, 
               home->devices[i].status == ON ? "ON" : "OFF");
    }
}

void automatedLighting(SmartHome *home, int hour) {
    if (hour >= 18 || hour < 6) {  // If it's evening or night
        switchDevice(home, "Living Room Light");
        switchDevice(home, "Bedroom Light");
    } else {
        printf("It's daytime. Lights will remain OFF.\n");
    }
}

void eveningRoutine(SmartHome *home) {
    printf("Starting evening routine...\n");
    switchDevice(home, "TV");
    switchDevice(home, "Living Room Light");
    switchDevice(home, "Heater");
}

void morningRoutine(SmartHome *home) {
    printf("Starting morning routine...\n");
    switchDevice(home, "Coffee Maker");
    switchDevice(home, "Living Room Light");
    switchDevice(home, "Heater");
}

int main() {
    SmartHome myHome;
    initializeSmartHome(&myHome);

    addDevice(&myHome, "Living Room Light");
    addDevice(&myHome, "Bedroom Light");
    addDevice(&myHome, "Kitchen Light");
    addDevice(&myHome, "TV");
    addDevice(&myHome, "Coffee Maker");
    addDevice(&myHome, "Heater");

    time_t t;
    struct tm *tm_info;
    time(&t);
    tm_info = localtime(&t);
    int currentHour = tm_info->tm_hour;

    listDevices(&myHome);
    automatedLighting(&myHome, currentHour);

    if (currentHour >= 20) {
        eveningRoutine(&myHome);
    } else if (currentHour < 6) {
        morningRoutine(&myHome);
    }

    printf("Smart home automation complete!\n");
    return 0;
}