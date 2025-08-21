//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LIGHT_ON 1
#define LIGHT_OFF 0
#define TEMP_THRESHOLD 22
#define MAX_DEVICES 10

typedef struct {
    char name[30];
    int status; // 1 for on, 0 for off
    int temperature; // Current temperature
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int deviceCount;
} Home;

void initHome(Home *home) {
    home->deviceCount = 0;
}

void addDevice(Home *home, const char *deviceName) {
    if (home->deviceCount < MAX_DEVICES) {
        strncpy(home->devices[home->deviceCount].name, deviceName, sizeof(home->devices[home->deviceCount].name) - 1);
        home->devices[home->deviceCount].status = LIGHT_OFF;
        home->devices[home->deviceCount].temperature = rand() % 30; // Random temperature from 0 to 29
        home->deviceCount++;
    } else {
        printf("Max devices reached!\n");
    }
}

void toggleLight(Home *home, const char *deviceName) {
    for (int i = 0; i < home->deviceCount; i++) {
        if (strcmp(home->devices[i].name, deviceName) == 0) {
            home->devices[i].status = !home->devices[i].status;
            printf("Toggling %s: %s\n", home->devices[i].name, home->devices[i].status == LIGHT_ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found!\n", deviceName);
}

void printDeviceStatus(Home *home) {
    for (int i = 0; i < home->deviceCount; i++) {
        printf("Device: %s, Status: %s, Temperature: %d°C\n", 
               home->devices[i].name, 
               home->devices[i].status == LIGHT_ON ? "ON" : "OFF", 
               home->devices[i].temperature);
    }
}

void checkTemperature(Home *home) {
    for (int i = 0; i < home->deviceCount; i++) {
        if (home->devices[i].temperature > TEMP_THRESHOLD) {
            printf("Warning! Temperature in %s is too high (%d°C). Turning off!\n", 
                   home->devices[i].name, 
                   home->devices[i].temperature);
            home->devices[i].status = LIGHT_OFF;
        }
    }
}

void simulateTemperatureChange(Home *home) {
    for (int i = 0; i < home->deviceCount; i++) {
        home->devices[i].temperature += (rand() % 5) - 2; // Change temp slightly
        if (home->devices[i].temperature < 0) home->devices[i].temperature = 0;
        if (home->devices[i].temperature > 30) home->devices[i].temperature = 30;
    }
}

int main() {
    srand(time(NULL));
    Home myHome;
    initHome(&myHome);

    // Add devices to the smart home
    addDevice(&myHome, "Living Room Light");
    addDevice(&myHome, "Kitchen Light");
    addDevice(&myHome, "Bedroom Light");
    
    // Operations
    printDeviceStatus(&myHome);
    
    toggleLight(&myHome, "Living Room Light");
    printDeviceStatus(&myHome);
    
    // Simulate temperature changes
    for (int i = 0; i < 5; i++) { // Simulate for 5 time units
        printf("\n--- Time Unit %d ---\n", i + 1);
        simulateTemperatureChange(&myHome);
        printDeviceStatus(&myHome);
        checkTemperature(&myHome);
    }
    
    // Final status check
    printf("\nFinal Device Status:\n");
    printDeviceStatus(&myHome);
    
    return 0;
}