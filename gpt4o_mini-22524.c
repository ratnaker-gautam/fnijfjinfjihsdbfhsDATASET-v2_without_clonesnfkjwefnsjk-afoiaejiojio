//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100

typedef struct {
    char name[30];
    int is_on;
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

void add_device(const char* device_name) {
    if (device_count < MAX_DEVICES) {
        strncpy(devices[device_count].name, device_name, sizeof(devices[device_count].name));
        devices[device_count].is_on = 0; // Device is initially off
        device_count++;
        printf("Device %s added successfully.\n", device_name);
    } else {
        printf("Maximum number of devices reached!\n");
    }
}

void toggle_device(const char* device_name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, device_name) == 0) {
            devices[i].is_on = !devices[i].is_on;
            printf("%s is now %s.\n", device_name, devices[i].is_on ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found!\n", device_name);
}

void list_devices() {
    if (device_count == 0) {
        printf("No devices found.\n");
        return;
    }
    
    printf("Devices List:\n");
    for (int i = 0; i < device_count; i++) {
        printf(" - %s: %s\n", devices[i].name, devices[i].is_on ? "ON" : "OFF");
    }
}

void control_lights() {
    char command[30];
    printf("Enter light command (toggle/list): ");
    scanf("%s", command);
    if (strcmp(command, "toggle") == 0) {
        toggle_device("Light");
    } else if (strcmp(command, "list") == 0) {
        list_devices();
    } else {
        printf("Invalid command!\n");
    }
}

void control_thermostat() {
    char command[30];
    printf("Enter thermostat command (toggle/list): ");
    scanf("%s", command);
    if (strcmp(command, "toggle") == 0) {
        toggle_device("Thermostat");
    } else if (strcmp(command, "list") == 0) {
        list_devices();
    } else {
        printf("Invalid command!\n");
    }
}

void control_security_system() {
    char command[30];
    printf("Enter security command (toggle/list): ");
    scanf("%s", command);
    if (strcmp(command, "toggle") == 0) {
        toggle_device("Security System");
    } else if (strcmp(command, "list") == 0) {
        list_devices();
    } else {
        printf("Invalid command!\n");
    }
}

int main() {
    printf("Smart Home Automation System\n");
    
    // Adding devices
    add_device("Light");
    add_device("Thermostat");
    add_device("Security System");
    
    int running = 1;
    while (running) {
        printf("\nControl Menu:\n");
        printf("1. Control Lights\n");
        printf("2. Control Thermostat\n");
        printf("3. Control Security System\n");
        printf("4. List All Devices\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        
        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                control_lights();
                break;
            case 2:
                control_thermostat();
                break;
            case 3:
                control_security_system();
                break;
            case 4:
                list_devices();
                break;
            case 5:
                running = 0;
                printf("Exiting system.\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    return 0;
}