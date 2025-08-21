//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_ACTIONS 10

typedef struct device {
    char name[32];
    char type[32];
    int state;
} device_t;

typedef struct action {
    char name[32];
    char description[128];
    void (*function)(device_t *, int);
} action_t;

device_t devices[MAX_DEVICES];
action_t actions[MAX_ACTIONS];

int num_devices = 0;
int num_actions = 0;

void add_device(char *name, char *type, int state) {
    strcpy(devices[num_devices].name, name);
    strcpy(devices[num_devices].type, type);
    devices[num_devices].state = state;
    num_devices++;
}

void add_action(char *name, char *description, void (*function)(device_t *, int)) {
    strcpy(actions[num_actions].name, name);
    strcpy(actions[num_actions].description, description);
    actions[num_actions].function = function;
    num_actions++;
}

void turn_on(device_t *device, int state) {
    device->state = 1;
}

void turn_off(device_t *device, int state) {
    device->state = 0;
}

void toggle(device_t *device, int state) {
    device->state = !device->state;
}

int main() {
    add_device("Living Room Light", "Light", 0);
    add_device("Kitchen Light", "Light", 0);
    add_device("Bedroom Light", "Light", 0);
    add_device("Thermostat", "Thermostat", 72);

    add_action("Turn On", "Turns on the specified device", turn_on);
    add_action("Turn Off", "Turns off the specified device", turn_off);
    add_action("Toggle", "Toggles the state of the specified device", toggle);

    char input[128];
    while (1) {
        printf("> ");
        fgets(input, 128, stdin);

        char *command = strtok(input, " ");
        char *device_name = strtok(NULL, " ");
        int state = atoi(strtok(NULL, " "));

        int i;
        for (i = 0; i < num_devices; i++) {
            if (strcmp(devices[i].name, device_name) == 0) {
                for (int j = 0; j < num_actions; j++) {
                    if (strcmp(actions[j].name, command) == 0) {
                        actions[j].function(&devices[i], state);
                        break;
                    }
                }
                break;
            }
        }
    }

    return 0;
}