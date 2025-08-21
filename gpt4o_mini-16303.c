//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10

typedef struct {
    char name[20];
    int isOn;
} Device;

Device devices[MAX_DEVICES];
int deviceCount = 0;

// Function prototypes
void addDevice(const char *name);
void toggleDevice(const char *name);
void listDevices();
void showMenu();
void processChoice(int choice);

int main() {
    int choice;

    // Add some default devices
    addDevice("Living Room Light");
    addDevice("Bedroom Light");
    addDevice("Smart Thermostat");
    
    while(1) {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            printf("Exiting the smart home system.\n");
            break;
        }

        processChoice(choice);
    }

    return 0;
}

// Function to add a device to the system
void addDevice(const char *name) {
    if (deviceCount < MAX_DEVICES) {
        strcpy(devices[deviceCount].name, name);
        devices[deviceCount].isOn = 0; // Initially off
        deviceCount++;
    } else {
        printf("Device limit reached!\n");
    }
}

// Function to toggle the state of a device
void toggleDevice(const char *name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].isOn = !devices[i].isOn;
            if (devices[i].isOn) {
                printf("%s is now ON.\n", devices[i].name);
            } else {
                printf("%s is now OFF.\n", devices[i].name);
            }
            return;
        }
    }
    printf("Device %s not found!\n", name);
}

// Function to list all devices and their states
void listDevices() {
    printf("\nCurrent Devices:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("%s : %s\n", devices[i].name, devices[i].isOn ? "ON" : "OFF");
    }
    printf("\n");
}

// Function to show the main menu
void showMenu() {
    printf("\n*** Smart Home Automation ***\n");
    printf("1. List all devices\n");
    printf("2. Toggle device state\n");
    printf("0. Exit\n");
}

// Function to handle user selection from the menu
void processChoice(int choice) {
    char deviceName[20];

    switch (choice) {
        case 1:
            listDevices();
            break;
        case 2:
            printf("Enter the device name to toggle: ");
            scanf("%s", deviceName);
            toggleDevice(deviceName);
            break;
        case 0:
            // Exiting handled in main()
            break;
        default:
            printf("Invalid choice! Please try again.\n");
            break;
    }
}