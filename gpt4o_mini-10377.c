//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10

typedef struct {
    char name[50];
    int state; // 0 for OFF, 1 for ON
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int count;
} SmartHome;

void initializeHome(SmartHome *home) {
    home->count = 0;
}

void addDevice(SmartHome *home, const char *name) {
    if (home->count < MAX_DEVICES) {
        strcpy(home->devices[home->count].name, name);
        home->devices[home->count].state = 0; // Initially OFF
        home->count++;
        printf("Added device: %s\n", name);
    } else {
        printf("Device limit reached!\n");
    }
}

void toggleDevice(SmartHome *home, const char *name) {
    for (int i = 0; i < home->count; i++) {
        if (strcmp(home->devices[i].name, name) == 0) {
            home->devices[i].state = !home->devices[i].state;  // Toggle state
            printf("Toggled device %s to %s\n", name, home->devices[i].state ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found!\n", name);
}

void showDevices(SmartHome *home) {
    printf("Connected devices:\n");
    for (int i = 0; i < home->count; i++) {
        printf("%s: %s\n", home->devices[i].name, home->devices[i].state ? "ON" : "OFF");
    }
}

void controlThermostat(int *temperature) {
    int new_temp;
    printf("Current Temperature: %d\n", *temperature);
    printf("Enter new temperature: ");
    scanf("%d", &new_temp);
    *temperature = new_temp;
    printf("Thermostat set to %d degrees.\n", *temperature);
}

void activateSecurity() {
    printf("Security system activated. Monitoring for intrusions...\n");
}

void deactivateSecurity() {
    printf("Security system deactivated. You are safe.\n");
}

int main() {
    SmartHome myHome;
    initializeHome(&myHome);

    addDevice(&myHome, "Living Room Light");
    addDevice(&myHome, "Kitchen Light");
    addDevice(&myHome, "Thermostat");
    addDevice(&myHome, "Front Door Lock");

    int temperature = 22; // Default temperature

    int choice;
    char deviceName[50];

    do {
        printf("\n----- Smart Home Automation -----\n");
        printf("1. Toggle Device\n");
        printf("2. Show Devices\n");
        printf("3. Control Thermostat\n");
        printf("4. Activate Security\n");
        printf("5. Deactivate Security\n");
        printf("6. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter device name to toggle: ");
                scanf("%s", deviceName);
                toggleDevice(&myHome, deviceName);
                break;
            case 2:
                showDevices(&myHome);
                break;
            case 3:
                controlThermostat(&temperature);
                break;
            case 4:
                activateSecurity();
                break;
            case 5:
                deactivateSecurity();
                break;
            case 6:
                printf("Exiting Smart Home Automation...\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}