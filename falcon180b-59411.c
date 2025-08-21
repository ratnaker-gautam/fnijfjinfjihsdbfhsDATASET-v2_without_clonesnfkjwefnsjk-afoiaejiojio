//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20
#define MAX_DEVICE_NAME_LENGTH 20

typedef struct {
    char name[MAX_DEVICE_NAME_LENGTH];
    int status;
} device_t;

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int (*func)(device_t *, char *);
} command_t;

int turn_on(device_t *device, char *command) {
    printf("%s is turned on.\n", device->name);
    device->status = 1;
    return 0;
}

int turn_off(device_t *device, char *command) {
    printf("%s is turned off.\n", device->name);
    device->status = 0;
    return 0;
}

int set_brightness(device_t *device, char *command) {
    char *brightness_str = strtok(command, " ");
    int brightness = atoi(brightness_str);
    printf("%s brightness is set to %d.\n", device->name, brightness);
    device->status = brightness;
    return 0;
}

command_t commands[MAX_COMMANDS] = {
    {"turn_on", turn_on},
    {"turn_off", turn_off},
    {"set_brightness", set_brightness}
};

int main() {
    device_t devices[MAX_DEVICES];
    int num_devices = 0;

    strcpy(devices[num_devices].name, "living_room_light");
    devices[num_devices].status = 0;
    num_devices++;

    strcpy(devices[num_devices].name, "bedroom_light");
    devices[num_devices].status = 0;
    num_devices++;

    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter command: ");
        scanf("%s", input);

        char *command = strtok(input, " ");
        command_t *cmd = NULL;

        for (int i = 0; i < MAX_COMMANDS; i++) {
            if (strcmp(commands[i].command, command) == 0) {
                cmd = &commands[i];
                break;
            }
        }

        if (cmd == NULL) {
            printf("Invalid command.\n");
        } else {
            char *device_name = strtok(NULL, " ");

            for (int i = 0; i < num_devices; i++) {
                if (strcmp(devices[i].name, device_name) == 0) {
                    cmd->func(&devices[i], input);
                    break;
                }
            }
        }
    }

    return 0;
}