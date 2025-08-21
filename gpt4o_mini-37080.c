//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10

typedef enum {
    OFF,
    ON
} DeviceState;

typedef struct {
    char name[30];
    DeviceState state;
    int temperature; // For thermostat
} SmartDevice;

typedef struct {
    SmartDevice devices[MAX_DEVICES];
    int deviceCount;
} SmartHome;

// Function prototypes
void initializeSmartHome(SmartHome *home);
void addDevice(SmartHome *home, const char *name);
void toggleDevice(SmartHome *home, const char *name);
void setTemperature(SmartHome *home, int temperature);
void showStatus(SmartHome *home);
void displayMenu(SmartHome *home);

// Main function
int main() {
    SmartHome myHome;
    initializeSmartHome(&myHome);
    displayMenu(&myHome);
    return 0;
}

// Initialize Smart Home
void initializeSmartHome(SmartHome *home) {
    home->deviceCount = 0;
    strcpy(home->devices[home->deviceCount++].name, "Living Room Light");
    strcpy(home->devices[home->deviceCount++].name, "Kitchen Light");
    strcpy(home->devices[home->deviceCount++].name, "Thermostat");
    strcpy(home->devices[home->deviceCount++].name, "Security Camera");
    // Set the initial states
    for (int i = 0; i < home->deviceCount; i++) {
        home->devices[i].state = OFF;
        home->devices[i].temperature = 22; // Default temperature for thermostat
    }
}

// Add a new device to the smart home
void addDevice(SmartHome *home, const char *name) {
    if (home->deviceCount < MAX_DEVICES) {
        strcpy(home->devices[home->deviceCount++].name, name);
        home->devices[home->deviceCount - 1].state = OFF;
        home->devices[home->deviceCount - 1].temperature = 22;
        printf("Device \"%s\" added successfully!\n", name);
    } else {
        printf("Device limit reached, cannot add more devices.\n");
    }
}

// Toggle the state of a device
void toggleDevice(SmartHome *home, const char *name) {
    for (int i = 0; i < home->deviceCount; i++) {
        if (strcmp(home->devices[i].name, name) == 0) {
            home->devices[i].state = (home->devices[i].state == OFF) ? ON : OFF;
            printf("Device \"%s\" is now %s.\n", name, (home->devices[i].state == ON) ? "ON" : "OFF");
            return;
        }
    }
    printf("Device \"%s\" not found.\n", name);
}

// Set the temperature of thermostat
void setTemperature(SmartHome *home, int temperature) {
    for (int i = 0; i < home->deviceCount; i++) {
        if (strcmp(home->devices[i].name, "Thermostat") == 0) {
            home->devices[i].temperature = temperature;
            printf("Thermostat temperature set to %d°C.\n", temperature);
            return;
        }
    }
}

// Show the current status of devices
void showStatus(SmartHome *home) {
    printf("Status of Smart Home Devices:\n");
    for (int i = 0; i < home->deviceCount; i++) {
        printf("Device: %s, State: %s", home->devices[i].name, 
               home->devices[i].state == ON ? "ON" : "OFF");
        if (strcmp(home->devices[i].name, "Thermostat") == 0) {
            printf(", Temperature: %d°C", home->devices[i].temperature);
        }
        printf("\n");
    }
}

// Display menu for user interaction
void displayMenu(SmartHome *home) {
    int choice, temperature;
    char deviceName[30];

    do {
        printf("\nSmart Home Automation Menu:\n");
        printf("1. Toggle Device\n");
        printf("2. Set Thermostat Temperature\n");
        printf("3. Show Device Status\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter the device name to toggle: ");
                scanf("%s", deviceName);
                toggleDevice(home, deviceName);
                break;
            case 2:
                printf("Enter the desired temperature: ");
                scanf("%d", &temperature);
                setTemperature(home, temperature);
                break;
            case 3:
                showStatus(home);
                break;
            case 4:
                printf("Exiting the Smart Home Automation System.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);
}