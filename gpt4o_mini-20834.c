//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 30

typedef enum {
    OFF,
    ON
} state_t;

typedef struct {
    char name[NAME_LENGTH];
    state_t state;
} device_t;

void initialize_devices(device_t devices[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(devices[i].name, NAME_LENGTH, "Device %d", i + 1);
        devices[i].state = OFF;
    }
}

void print_devices(const device_t devices[], int count) {
    printf("Smart Home Devices:\n");
    for (int i = 0; i < count; i++) {
        printf("%s is %s\n", devices[i].name, devices[i].state == ON ? "ON" : "OFF");
    }
}

void toggle_device(device_t *device) {
    device->state = (device->state == ON) ? OFF : ON;
}

void usage() {
    printf("Usage:\n");
    printf("1. List devices (enter 'list')\n");
    printf("2. Toggle a device (enter 'toggle <device_number>')\n");
    printf("3. Show device status (enter 'status <device_number>')\n");
    printf("4. Exit (enter 'exit')\n");
}

int main() {
    device_t devices[MAX_DEVICES];
    int device_count = 5; // Example: 5 devices
    char command[100];
    
    initialize_devices(devices, device_count);
    
    printf("Welcome to the Smart Home Automation System!\n");
    usage();

    while (1) {
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character
        
        if (strcmp(command, "list") == 0) {
            print_devices(devices, device_count);
        } else if (strncmp(command, "toggle ", 7) == 0) {
            int device_number = atoi(command + 7) - 1;
            if (device_number >= 0 && device_number < device_count) {
                toggle_device(&devices[device_number]);
                printf("%s toggled\n", devices[device_number].name);
            } else {
                printf("Invalid device number!\n");
            }
        } else if (strncmp(command, "status ", 7) == 0) {
            int device_number = atoi(command + 7) - 1;
            if (device_number >= 0 && device_number < device_count) {
                const char *state_string = devices[device_number].state == ON ? "ON" : "OFF";
                printf("%s is currently %s\n", devices[device_number].name, state_string);
            } else {
                printf("Invalid device number!\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Smart Home Automation System. Goodbye!\n");
            break;
        } else {
            printf("Unknown command!\n");
            usage();
        }
    }
    
    return 0;
}