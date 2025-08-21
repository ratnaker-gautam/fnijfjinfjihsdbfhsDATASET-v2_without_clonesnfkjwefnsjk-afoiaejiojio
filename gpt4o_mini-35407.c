//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 100

typedef enum { OFF, ON } State;

typedef struct {
    char name[50];
    State state;
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

void add_device(const char *name) {
    if (device_count < MAX_DEVICES) {
        strncpy(devices[device_count].name, name, sizeof(devices[device_count].name) - 1);
        devices[device_count].state = OFF;
        device_count++;
        printf("Device %s added.\n", name);
    } else {
        printf("Cannot add more devices. Limit reached.\n");
    }
}

void toggle_device(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = (devices[i].state == ON) ? OFF : ON;
            printf("Device %s turned %s.\n", devices[i].name, devices[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

void list_devices() {
    printf("List of devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf(" - %s: %s\n", devices[i].name, devices[i].state == ON ? "ON" : "OFF");
    }
}

void check_temperature() {
    // Simulate temperature reading
    srand(time(NULL));
    int temperature = rand() % 30 + 10; // Random temperature between 10°C and 40°C
    printf("Current temperature is %d°C\n", temperature);
}

void activate_security() {
    printf("Security system activated!\n");
}

void deactivate_security() {
    printf("Security system deactivated!\n");
}

void display_menu() {
    printf("\n===== Smart Home Automation =====\n");
    printf("1. Add Device\n");
    printf("2. Toggle Device\n");
    printf("3. List Devices\n");
    printf("4. Check Temperature\n");
    printf("5. Activate Security\n");
    printf("6. Deactivate Security\n");
    printf("7. Exit\n");
    printf("=================================\n");
}

int main() {
    int choice;
    char device_name[50];

    // Add initial devices
    add_device("Living Room Light");
    add_device("Thermostat");
    add_device("Front Door Security");
    
    while (1) {
        display_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter device name: ");
                scanf("%s", device_name);
                add_device(device_name);
                break;
            case 2:
                printf("Enter device name to toggle: ");
                scanf("%s", device_name);
                toggle_device(device_name);
                break;
            case 3:
                list_devices();
                break;
            case 4:
                check_temperature();
                break;
            case 5:
                activate_security();
                break;
            case 6:
                deactivate_security();
                break;
            case 7:
                printf("Exiting...\n");
                exit(0);
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}