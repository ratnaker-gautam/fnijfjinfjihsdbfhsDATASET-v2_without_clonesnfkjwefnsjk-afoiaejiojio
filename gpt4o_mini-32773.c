//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 10
#define DEVICE_NAME_LEN 30

typedef enum {
    DEVICE_OFF,
    DEVICE_ON
} DeviceState;

typedef struct {
    char name[DEVICE_NAME_LEN];
    DeviceState state;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int device_count = 0;

void init_devices() {
    strcpy(devices[0].name, "Living Room Light");
    devices[0].state = DEVICE_OFF;
    strcpy(devices[1].name, "Thermostat");
    devices[1].state = DEVICE_OFF;
    strcpy(devices[2].name, "Security Camera");
    devices[2].state = DEVICE_OFF;
    device_count = 3;
}

void display_devices() {
    printf("\nSmart Home Devices:\n");
    for(int i = 0; i < device_count; i++) {
        printf("%d. %s - %s\n", i + 1, devices[i].name,
               devices[i].state == DEVICE_ON ? "ON" : "OFF");
    }
    printf("\n");
}

void toggle_device(int index) {
    if (index >= 0 && index < device_count) {
        devices[index].state = (devices[index].state == DEVICE_OFF) ? DEVICE_ON : DEVICE_OFF;
        printf("%s is now %s.\n", devices[index].name,
               devices[index].state == DEVICE_ON ? "ON" : "OFF");
    } else {
        printf("Invalid device index.\n");
    }
}

void schedule_device(int index, int seconds) {
    if (index >= 0 && index < device_count) {
        printf("Scheduling %s to turn ON in %d seconds...\n", devices[index].name, seconds);
        sleep(seconds);
        devices[index].state = DEVICE_ON;
        printf("%s is now ON after scheduled time.\n", devices[index].name);
    } else {
        printf("Invalid device index for scheduling.\n");
    }
}

void command_parser(char *command) {
    char action[100];
    int device_number, time;

    if (sscanf(command, "%s %d", action, &device_number) == 2) {
        device_number -= 1;  // Convert to zero-based index
        if (strcmp(action, "toggle") == 0) {
            toggle_device(device_number);
        } else if (strcmp(action, "schedule") == 0) {
            if (sscanf(command, "schedule %d %d", &device_number, &time) == 2) {
                device_number -= 1;  // Convert to zero-based index
                schedule_device(device_number, time);
            }
        } else {
            printf("Unknown action: %s\n", action);
        }
    } else {
        printf("Invalid command format.\n");
    }
}

int main() {
    char command[100];

    init_devices();
    
    while (1) {
        display_devices();
        printf("Enter command (toggle <device_number> or schedule <device_number> <seconds>): ");
        if (fgets(command, sizeof(command), stdin) != NULL) {
            command[strcspn(command, "\n")] = 0; // Remove newline character
            if (strcmp(command, "exit") == 0) {
                break;
            }
            command_parser(command);
        }
    }

    printf("Exiting Smart Home Automation system.\n");
    return 0;
}