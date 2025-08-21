//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 50

typedef enum {
    LIGHT,
    THERMOSTAT,
    SECURITY_CAMERA,
} DeviceType;

typedef struct {
    char name[30];
    DeviceType type;
    int status; // 1 for ON, 0 for OFF
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int deviceCount;
} SmartHome;

void initializeSmartHome(SmartHome* home) {
    home->deviceCount = 0;
}

void addDevice(SmartHome* home, const char* name, DeviceType type) {
    if (home->deviceCount < MAX_DEVICES) {
        strcpy(home->devices[home->deviceCount].name, name);
        home->devices[home->deviceCount].type = type;
        home->devices[home->deviceCount].status = 0; // Initially Off
        home->deviceCount++;
    } else {
        printf("Max device limit reached.\n");
    }
}

void toggleDevice(SmartHome* home, const char* name) {
    for (int i = 0; i < home->deviceCount; i++) {
        if (strcmp(home->devices[i].name, name) == 0) {
            home->devices[i].status = !home->devices[i].status;
            printf("The %s is now %s.\n", name, home->devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device not found: %s\n", name);
}

void reportStatus(SmartHome* home) {
    printf("Smart Home Status Report:\n");
    for (int i = 0; i < home->deviceCount; i++) {
        printf("- %s (%s): %s\n",
               home->devices[i].name,
               home->devices[i].type == LIGHT ? "Light" :
               home->devices[i].type == THERMOSTAT ? "Thermostat" : "Security Camera",
               home->devices[i].status ? "ON" : "OFF");
    }
}

void detailInvestigation(const SmartHome* home) {
    time_t now;
    time(&now);
    char* timestamp = ctime(&now);
    printf("\nInvestigation Report on %s", timestamp);
    
    for (int i = 0; i < home->deviceCount; i++) {
        if (home->devices[i].status == 0) {
            printf("Suspect Device: %s is currently OFF and may need investigation.\n", home->devices[i].name);
        } else {
            printf("Witness Device: %s is currently ON, it may have seen something.\n", home->devices[i].name);
        }
    }
}

int main() {
    SmartHome mySmartHome;
    initializeSmartHome(&mySmartHome);

    addDevice(&mySmartHome, "Living Room Light", LIGHT);
    addDevice(&mySmartHome, "Hall Thermostat", THERMOSTAT);
    addDevice(&mySmartHome, "Front Door Camera", SECURITY_CAMERA);
    addDevice(&mySmartHome, "Backyard Light", LIGHT);

    toggleDevice(&mySmartHome, "Living Room Light");
    toggleDevice(&mySmartHome, "Hall Thermostat");

    reportStatus(&mySmartHome);
    detailInvestigation(&mySmartHome);

    toggleDevice(&mySmartHome, "Front Door Camera"); // Toggle a device not initially turned on

    reportStatus(&mySmartHome);
    detailInvestigation(&mySmartHome);

    return 0;
}