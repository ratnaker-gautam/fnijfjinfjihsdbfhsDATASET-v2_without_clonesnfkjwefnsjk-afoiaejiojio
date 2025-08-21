//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10

typedef struct {
    char name[50];
    int status; // 0 = OFF, 1 = ON
} SmartDevice;

typedef struct {
    SmartDevice devices[MAX_DEVICES];
    int device_count;
} SmartHome;

void initSmartHome(SmartHome *home) {
    home->device_count = 0;
}

void addDevice(SmartHome *home, const char *name) {
    if (home->device_count < MAX_DEVICES) {
        strcpy(home->devices[home->device_count].name, name);
        home->devices[home->device_count].status = 0; // Device starts OFF
        home->device_count++;
        printf("Device '%s' added successfully.\n", name);
    } else {
        printf("Device limit reached! Cannot add more devices.\n");
    }
}

void toggleDevice(SmartHome *home, const char *name) {
    for (int i = 0; i < home->device_count; i++) {
        if (strcmp(home->devices[i].name, name) == 0) {
            home->devices[i].status = !home->devices[i].status; // Toggle status
            printf("Device '%s' is now %s.\n", home->devices[i].name,
                   home->devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void showDevices(SmartHome *home) {
    printf("\n-- Smart Home Devices --\n");
    for (int i = 0; i < home->device_count; i++) {
        printf("%s: %s\n", home->devices[i].name,
               home->devices[i].status ? "ON" : "OFF");
    }
    printf("------------------------\n");
}

void simulateEnvironmentalChanges(SmartHome *home) {
    printf("Simulating environmental changes...\n");
    for (int i = 0; i < home->device_count; i++) {
        if (strcmp(home->devices[i].name, "Living Room Light") == 0) {
            home->devices[i].status = (rand() % 2); // Randomly turn on/off
        }
    }
}

void automateMorningRoutine(SmartHome *home) {
    printf("\nStarting morning routine...\n");
    toggleDevice(home, "Living Room Light");
    toggleDevice(home, "Coffee Maker");
    showDevices(home);
}

void automateEveningRoutine(SmartHome *home) {
    printf("\nStarting evening routine...\n");
    toggleDevice(home, "Living Room Light");
    toggleDevice(home, "Television");
    showDevices(home);
}

int main() {
    SmartHome myHome;
    initSmartHome(&myHome);

    addDevice(&myHome, "Living Room Light");
    addDevice(&myHome, "Kitchen Light");
    addDevice(&myHome, "Coffee Maker");
    addDevice(&myHome, "Television");
    
    simulateEnvironmentalChanges(&myHome);
    
    showDevices(&myHome);
    
    automateMorningRoutine(&myHome);

    sleep(2);  // Simulating time before evening routine
    automateEveningRoutine(&myHome);
    
    return 0;
}