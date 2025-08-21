//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define NAME_LENGTH 50

typedef enum {
    LIGHT,
    THERMOSTAT,
    DOOR_LOCK
} DeviceType;

typedef struct {
    char name[NAME_LENGTH];
    DeviceType type;
    int status; // 0: off, 1: on
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

void add_device(const char *name, DeviceType type) {
    if (device_count >= MAX_DEVICES) {
        printf("Device limit reached!\n");
        return;
    }
    strcpy(devices[device_count].name, name);
    devices[device_count].type = type;
    devices[device_count].status = 0; // Initially off
    device_count++;
    printf("Added device: %s\n", name);
}

void toggle_device(int index) {
    if (index < 0 || index >= device_count) {
        printf("Invalid device index!\n");
        return;
    }
    devices[index].status = !devices[index].status;
    printf("Toggled device %s: %s\n", devices[index].name, 
           devices[index].status ? "On" : "Off");
}

void list_devices() {
    printf("Smart Home Devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf("%d: %s (%s) - %s\n", i,
               devices[i].name,
               devices[i].type == LIGHT ? "Light" : 
               devices[i].type == THERMOSTAT ? "Thermostat" : "Door Lock",
               devices[i].status ? "On" : "Off");
    }
}

void activate_thermostat(int temperature) {
    for (int i = 0; i < device_count; i++) {
        if (devices[i].type == THERMOSTAT) {
            printf("Thermostat activated at %d degrees.\n", temperature);
            return;
        }
    }
    printf("No thermostat found!\n");
}

void lock_door() {
    for (int i = 0; i < device_count; i++) {
        if (devices[i].type == DOOR_LOCK) {
            toggle_device(i);
            printf("Door locked.\n");
            return;
        }
    }
    printf("No door lock found!\n");
}

void unlock_door() {
    for (int i = 0; i < device_count; i++) {
        if (devices[i].type == DOOR_LOCK) {
            toggle_device(i);
            printf("Door unlocked.\n");
            return;
        }
    }
    printf("No door lock found!\n");
}

int main() {
    int choice, index, temperature;

    // Sample devices
    add_device("Living Room Light", LIGHT);
    add_device("Bedroom Light", LIGHT);
    add_device("Main Thermostat", THERMOSTAT);
    add_device("Front Door Lock", DOOR_LOCK);

    do {
        printf("\nSmart Home Menu:\n");
        printf("1. List Devices\n");
        printf("2. Toggle Device\n");
        printf("3. Activate Thermostat\n");
        printf("4. Lock Door\n");
        printf("5. Unlock Door\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                list_devices();
                break;
            case 2:
                printf("Enter device index to toggle: ");
                scanf("%d", &index);
                toggle_device(index);
                break;
            case 3:
                printf("Enter desired temperature: ");
                scanf("%d", &temperature);
                activate_thermostat(temperature);
                break;
            case 4:
                lock_door();
                break;
            case 5:
                unlock_door();
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}