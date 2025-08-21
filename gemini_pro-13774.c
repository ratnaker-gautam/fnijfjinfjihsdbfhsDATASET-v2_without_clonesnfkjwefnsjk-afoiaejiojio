//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10

typedef struct {
    char *name;
    int type;
    int state;
} device;

device devices[MAX_DEVICES];

void init_devices() {
    devices[0] = (device) { .name = "Light 1", .type = 1, .state = 0 };
    devices[1] = (device) { .name = "Light 2", .type = 1, .state = 0 };
    devices[2] = (device) { .name = "Fan 1", .type = 2, .state = 0 };
    devices[3] = (device) { .name = "Fan 2", .type = 2, .state = 0 };
    devices[4] = (device) { .name = "Thermostat 1", .type = 3, .state = 20 };
    devices[5] = (device) { .name = "Thermostat 2", .type = 3, .state = 22 };
    devices[6] = (device) { .name = "Door 1", .type = 4, .state = 0 };
    devices[7] = (device) { .name = "Door 2", .type = 4, .state = 0 };
    devices[8] = (device) { .name = "Window 1", .type = 5, .state = 0 };
    devices[9] = (device) { .name = "Window 2", .type = 5, .state = 0 };
}

void print_devices() {
    printf("Devices:\n");
    for (int i = 0; i < MAX_DEVICES; i++) {
        printf("  %s: ", devices[i].name);
        switch (devices[i].type) {
            case 1:
                printf("Light");
                break;
            case 2:
                printf("Fan");
                break;
            case 3:
                printf("Thermostat");
                break;
            case 4:
                printf("Door");
                break;
            case 5:
                printf("Window");
                break;
        }
        printf(" (%s)\n", devices[i].state ? "On" : "Off");
    }
}

void handle_command(char *command) {
    char *device_name = strtok(command, " ");
    char *action = strtok(NULL, " ");
    int device_index = -1;
    
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (strcmp(devices[i].name, device_name) == 0) {
            device_index = i;
            break;
        }
    }
    
    if (device_index == -1) {
        printf("Unknown device: %s\n", device_name);
        return;
    }
    
    if (strcmp(action, "on") == 0) {
        devices[device_index].state = 1;
        printf("%s turned on\n", devices[device_index].name);
    } else if (strcmp(action, "off") == 0) {
        devices[device_index].state = 0;
        printf("%s turned off\n", devices[device_index].name);
    } else if (strcmp(action, "set") == 0) {
        int value = atoi(strtok(NULL, " "));
        if (devices[device_index].type == 3) {
            devices[device_index].state = value;
            printf("%s set to %d degrees\n", devices[device_index].name, value);
        } else {
            printf("Invalid action for device type\n");
        }
    } else {
        printf("Unknown action: %s\n", action);
    }
}

int main() {
    init_devices();
    print_devices();
    
    char command[100];
    while (1) {
        printf("> ");
        fgets(command, 100, stdin);
        handle_command(command);
    }
    
    return 0;
}