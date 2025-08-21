//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 20

typedef enum {
    OFF,
    ON
} State;

typedef struct {
    char name[MAX_NAME_LENGTH];
    State state;
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

void addDevice(const char *name) {
    if (device_count < MAX_DEVICES) {
        strncpy(devices[device_count].name, name, MAX_NAME_LENGTH);
        devices[device_count].state = OFF; // Initialize new device as OFF
        device_count++;
        printf("Added device: %s\n", name);
    } else {
        printf("Device limit reached!\n");
    }
}

void toggleDevice(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = (devices[i].state == OFF) ? ON : OFF;
            printf("%s is now %s\n", name, devices[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found!\n", name);
}

void listDevices() {
    printf("\n--- Device List ---\n");
    for (int i = 0; i < device_count; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].state == ON ? "ON" : "OFF");
    }
    printf("--------------------\n");
}

void setThermostat(int temperature) {
    printf("Thermostat is now set to %d degrees.\n", temperature);
}

void displayMenu() {
    printf("\n--- Smart Home Automation ---\n");
    printf("1. Add Device\n");
    printf("2. Toggle Device\n");
    printf("3. List Devices\n");
    printf("4. Set Thermostat\n");
    printf("5. Exit\n");
    printf("------------------------------\n");
}

int main() {
    int choice;
    char name[MAX_NAME_LENGTH];
    int temp;

    // Adding initial devices (Just for fun)
    addDevice("Living Room Light");
    addDevice("Ceiling Fan");
    addDevice("Bedroom Light");
    addDevice("Thermostat");

    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter device name: ");
                scanf("%s", name);
                addDevice(name);
                break;

            case 2:
                printf("Enter device name to toggle: ");
                scanf("%s", name);
                toggleDevice(name);
                break;

            case 3:
                listDevices();
                break;

            case 4:
                printf("Enter temperature (in Celsius): ");
                scanf("%d", &temp);
                setThermostat(temp);
                break;

            case 5:
                printf("Exiting... Have a cozy day!\n");
                return 0;

            default:
                printf("Invalid option! Please try again.\n");
        }
    }
}