//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 50

typedef enum {
    OFF,
    ON
} State;

typedef struct {
    char name[NAME_LENGTH];
    State state;
} SmartDevice;

void initializeDevices(SmartDevice devices[], int count);
void toggleDevice(SmartDevice *device);
void printDevices(SmartDevice devices[], int count);
void controlDevice(SmartDevice devices[], int count, const char *deviceName, State newState);
void showMenu();

int main() {
    SmartDevice devices[MAX_DEVICES];
    int deviceCount = MAX_DEVICES;
    char command[NAME_LENGTH];
    State newState;

    initializeDevices(devices, deviceCount);
    
    while(1) {
        showMenu();
        printf("Enter command: ");
        scanf("%s", command);
        
        if (strcmp(command, "exit") == 0) {
            printf("Exiting the Smart Home Automation System\n");
            break;
        }
        
        if (strcmp(command, "list") == 0) {
            printDevices(devices, deviceCount);
            continue;
        }
        
        if (strcmp(command, "toggle") == 0) {
            printf("Enter device name to toggle: ");
            scanf("%s", command);
            for (int i = 0; i < deviceCount; i++) {
                if (strcmp(devices[i].name, command) == 0) {
                    toggleDevice(&devices[i]);
                    break;
                }
            }
            continue;
        }

        if (strcmp(command, "set") == 0) {
            printf("Enter device name to set: ");
            scanf("%s", command);
            printf("Turn on or off? (on/off): ");
            char state[4];
            scanf("%s", state);
            newState = (strcmp(state, "on") == 0) ? ON : OFF;

            controlDevice(devices, deviceCount, command, newState);
            continue;
        }
        
        printf("Invalid command. Please try again.\n");
    }

    return 0;
}

void initializeDevices(SmartDevice devices[], int count) {
    const char *defaultNames[] = {
        "LivingRoomLight",
        "KitchenLight",
        "BedroomLight",
        "GarageDoor",
        "Thermostat",
        "SecurityCamera",
        "SmartSpeaker",
        "TV",
        "AC",
        "WaterHeater"
    };

    for (int i = 0; i < count; i++) {
        strncpy(devices[i].name, defaultNames[i], NAME_LENGTH);
        devices[i].state = OFF;
    }
}

void toggleDevice(SmartDevice *device) {
    device->state = (device->state == OFF) ? ON : OFF;
    printf("Device %s is now %s\n", device->name, (device->state == ON) ? "ON" : "OFF");
}

void printDevices(SmartDevice devices[], int count) {
    printf("Current State of Smart Devices:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", devices[i].name, (devices[i].state == ON) ? "ON" : "OFF");
    }
}

void controlDevice(SmartDevice devices[], int count, const char *deviceName, State newState) {
    for (int i = 0; i < count; i++) {
        if (strcmp(devices[i].name, deviceName) == 0) {
            devices[i].state = newState;
            printf("Device %s is now %s\n", devices[i].name, 
                   (devices[i].state == ON) ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found!\n", deviceName);
}

void showMenu() {
    printf("\nAvailable Commands:\n");
    printf("1. list - List all devices\n");
    printf("2. toggle - Toggle a device state\n");
    printf("3. set - Set device state (on/off)\n");
    printf("4. exit - Exit the program\n");
}