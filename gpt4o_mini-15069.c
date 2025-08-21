//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 50

typedef enum {OFF, ON} State;

typedef struct {
    char name[MAX_NAME_LENGTH];
    State state;
} Device;

Device devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char* name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, MAX_NAME_LENGTH);
        devices[deviceCount].state = OFF;
        deviceCount++;
        printf("Device '%s' added.\n", name);
    } else {
        printf("Device limit reached. Cannot add more devices.\n");
    }
}

void toggleDevice(const char* name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = (devices[i].state == ON) ? OFF : ON;
            printf("Device '%s' is now %s.\n", devices[i].name, devices[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void showDevices() {
    printf("Smart Home Devices:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("  %s: %s\n", devices[i].name, devices[i].state == ON ? "ON" : "OFF");
    }
}

void turnOnDevice(const char* name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = ON;
            printf("Device '%s' turned ON.\n", name);
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void turnOffDevice(const char* name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = OFF;
            printf("Device '%s' turned OFF.\n", name);
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void scheduleDevice(const char* name, int seconds) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            printf("Scheduling device '%s' to turn ON after %d seconds.\n", name, seconds);
            sleep(seconds);
            devices[i].state = ON;
            printf("Device '%s' is now ON after scheduled delay.\n", name);
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

int main() {
    int choice;
    char deviceName[MAX_NAME_LENGTH];
    int scheduleTime;
    
    addDevice("Living Room Light");
    addDevice("Kitchen Light");
    addDevice("Hallway Light");
    
    while (1) {
        printf("\nSmart Home Control Panel:\n");
        printf("1. Show devices\n");
        printf("2. Toggle device\n");
        printf("3. Turn ON device\n");
        printf("4. Turn OFF device\n");
        printf("5. Schedule device ON\n");
        printf("6. Exit\n");
        
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                showDevices();
                break;
            case 2:
                printf("Enter device name to toggle: ");
                scanf("%s", deviceName);
                toggleDevice(deviceName);
                break;
            case 3:
                printf("Enter device name to turn ON: ");
                scanf("%s", deviceName);
                turnOnDevice(deviceName);
                break;
            case 4:
                printf("Enter device name to turn OFF: ");
                scanf("%s", deviceName);
                turnOffDevice(deviceName);
                break;
            case 5:
                printf("Enter device name to schedule ON: ");
                scanf("%s", deviceName);
                printf("Enter delay in seconds: ");
                scanf("%d", &scheduleTime);
                scheduleDevice(deviceName, scheduleTime);
                break;
            case 6:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
    
    return 0;
}