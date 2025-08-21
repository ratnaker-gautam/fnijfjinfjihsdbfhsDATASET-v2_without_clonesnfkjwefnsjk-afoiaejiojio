//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10

typedef struct {
    char name[30];
    int is_on;
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

void add_device(const char *name) {
    if (device_count < MAX_DEVICES) {
        strcpy(devices[device_count].name, name);
        devices[device_count].is_on = 0;  // Initially turned off
        device_count++;
        printf("%s has been added to the smart home system.\n", name);
    } else {
        printf("Device limit reached. Cannot add more devices.\n");
    }
}

void toggle_device(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].is_on = !devices[i].is_on; // Toggle state
            printf("%s is now %s.\n", devices[i].name, devices[i].is_on ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

void show_devices() {
    if (device_count == 0) {
        printf("No devices found.\n");
        return;
    }
    printf("Devices in the smart home system:\n");
    for (int i = 0; i < device_count; i++) {
        printf(" - %s: %s\n", devices[i].name, devices[i].is_on ? "ON" : "OFF");
    }
}

void set_temperature(int temperature) {
    printf("Thermostat set to %d degrees.\n", temperature);
}

void lock_door() {
    printf("The door has been locked.\n");
}

void unlock_door() {
    printf("The door has been unlocked.\n");
}

void show_menu() {
    printf("\n--- Smart Home Automation ---\n");
    printf("1. Add Device\n");
    printf("2. Toggle Device\n");
    printf("3. Show Devices\n");
    printf("4. Set Thermostat\n");
    printf("5. Lock Door\n");
    printf("6. Unlock Door\n");
    printf("0. Exit\n");
    printf("-----------------------------\n");
    printf("Choose an option: ");
}

int main() {
    int choice;
    char device_name[30];
    int temperature;

    // Initialize some devices
    add_device("Living Room Light");
    add_device("Kitchen Light");
    add_device("Bedroom Light");
    add_device("Heater");
    add_device("Front Door Lock");

    while (1) {
        show_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter device name to add: ");
                scanf("%s", device_name);
                add_device(device_name);
                break;
            case 2:
                printf("Enter device name to toggle: ");
                scanf("%s", device_name);
                toggle_device(device_name);
                break;
            case 3:
                show_devices();
                break;
            case 4:
                printf("Enter desired temperature: ");
                scanf("%d", &temperature);
                set_temperature(temperature);
                break;
            case 5:
                lock_door();
                break;
            case 6:
                unlock_door();
                break;
            case 0:
                printf("Exiting the smart home system. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    
    return 0;
}