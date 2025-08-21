//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define MAX_DEVICES 10

typedef struct {
    char name[30];
    int isOn;
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int deviceCount;
} SmartHome;

void initializeSmartHome(SmartHome *home) {
    home->deviceCount = 0;
}

void addDevice(SmartHome *home, const char *name) {
    if (home->deviceCount < MAX_DEVICES) {
        strcpy(home->devices[home->deviceCount].name, name);
        home->devices[home->deviceCount].isOn = FALSE;
        home->deviceCount++;
        printf("%s added!\n", name);
    } else {
        printf("Maximum devices reached! Can't add more.\n");
    }
}

void toggleDevice(SmartHome *home, const char *name) {
    for (int i = 0; i < home->deviceCount; i++) {
        if (strcmp(home->devices[i].name, name) == 0) {
            home->devices[i].isOn = !home->devices[i].isOn;
            printf("%s is now %s.\n", name, home->devices[i].isOn ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found!\n", name);
}

void displayDevices(SmartHome *home) {
    printf("Smart Home Device Status:\n");
    for (int i = 0; i < home->deviceCount; i++) {
        printf(" - %s: %s\n", home->devices[i].name, home->devices[i].isOn ? "ON" : "OFF");
    }
}

void menu(SmartHome *home) {
    int choice;
    char deviceName[30];

    do {
        printf("\nSmart Home Automation Menu:\n");
        printf("1. Add Device\n");
        printf("2. Toggle Device\n");
        printf("3. Display Devices\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter device name to add: ");
                scanf("%s", deviceName);
                addDevice(home, deviceName);
                break;
            case 2:
                printf("Enter device name to toggle: ");
                scanf("%s", deviceName);
                toggleDevice(home, deviceName);
                break;
            case 3:
                displayDevices(home);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);
}

int main() {
    SmartHome myHome;
    initializeSmartHome(&myHome);

    // Adding default devices
    addDevice(&myHome, "Living Room Light");
    addDevice(&myHome, "Kitchen Light");
    addDevice(&myHome, "Thermostat");
    addDevice(&myHome, "Security Camera");

    menu(&myHome);

    return 0;
}