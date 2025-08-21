//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 20

typedef enum {
    OFF,
    ON
} Status;

typedef struct {
    char name[NAME_LENGTH];
    Status status;
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int count;
} SmartHome;

void initializeSmartHome(SmartHome* home) {
    home->count = 0;
}

int addDevice(SmartHome* home, const char* name) {
    if (home->count >= MAX_DEVICES) {
        printf("Cannot add more devices, limit reached!\n");
        return -1;
    }
    strncpy(home->devices[home->count].name, name, NAME_LENGTH);
    home->devices[home->count].status = OFF;
    home->count++;
    return home->count - 1;
}

void toggleDevice(SmartHome* home, int deviceIndex) {
    if (deviceIndex < 0 || deviceIndex >= home->count) {
        printf("Invalid device index!\n");
        return;
    }
    home->devices[deviceIndex].status = (home->devices[deviceIndex].status == OFF) ? ON : OFF;
    const char* status = (home->devices[deviceIndex].status == ON) ? "ON" : "OFF";
    printf("Device %s is turned %s.\n", home->devices[deviceIndex].name, status);
}

void listDevices(SmartHome* home) {
    printf("Smart Home Device List:\n");
    for (int i = 0; i < home->count; i++) {
        const char* status = (home->devices[i].status == ON) ? "ON" : "OFF";
        printf("[%d]: %s - Status: %s\n", i, home->devices[i].name, status);
    }
}

void simulateTimePassing(SmartHome* home) {
    for (int i = 0; i < home->count; i++) {
        if (home->devices[i].status == ON) {
            printf("The device %s is doing its function...\n", home->devices[i].name);
        }
    }
}

int main() {
    SmartHome myHome;
    initializeSmartHome(&myHome);

    printf("Welcome to Smart Home Automation System!\n");

    // Adding devices
    addDevice(&myHome, "Living Room Light");
    addDevice(&myHome, "Thermostat");
    addDevice(&myHome, "Smart Lock");
    addDevice(&myHome, "Coffee Maker");
    addDevice(&myHome, "TV");

    // List devices
    listDevices(&myHome);
    printf("\n");

    // Toggle devices
    toggleDevice(&myHome, 0); // Toggle Living Room Light ON
    toggleDevice(&myHome, 1); // Toggle Thermostat ON
    printf("\n");

    // Simulate passing time
    simulateTimePassing(&myHome);
    printf("\n");

    // Toggle devices again
    toggleDevice(&myHome, 0); // Toggle Living Room Light OFF
    toggleDevice(&myHome, 3); // Toggle Coffee Maker ON
    printf("\n");

    // List devices again
    listDevices(&myHome);
    printf("\n");

    // Simulate again
    simulateTimePassing(&myHome);

    // Cleaning up
    printf("Cleaning up the smart home system...\n");
    return 0;
}