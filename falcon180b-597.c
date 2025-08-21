//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define NUM_DEVICES 10
#define MAX_COMMAND_LENGTH 20

typedef struct {
    char name[MAX_COMMAND_LENGTH];
    bool status;
} device_t;

int main() {
    device_t devices[NUM_DEVICES];
    int num_devices = 0;
    char input[MAX_COMMAND_LENGTH];

    // Initialize devices
    strcpy(devices[num_devices].name, "Living Room Lamp");
    devices[num_devices].status = false;
    num_devices++;

    strcpy(devices[num_devices].name, "Bedroom Lamp");
    devices[num_devices].status = false;
    num_devices++;

    strcpy(devices[num_devices].name, "Kitchen Light");
    devices[num_devices].status = false;
    num_devices++;

    strcpy(devices[num_devices].name, "TV");
    devices[num_devices].status = false;
    num_devices++;

    strcpy(devices[num_devices].name, "Air Conditioner");
    devices[num_devices].status = false;
    num_devices++;

    // Add more devices as needed

    while (true) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "list") == 0) {
            printf("List of devices:\n");
            for (int i = 0; i < num_devices; i++) {
                printf("%s\n", devices[i].name);
            }
        } else if (strcmp(input, "on") == 0) {
            char device_name[MAX_COMMAND_LENGTH];
            printf("Enter device name: ");
            fgets(device_name, MAX_COMMAND_LENGTH, stdin);

            for (int i = 0; i < num_devices; i++) {
                if (strcmp(devices[i].name, device_name) == 0) {
                    devices[i].status = true;
                    printf("%s turned on.\n", devices[i].name);
                    break;
                }
            }
        } else if (strcmp(input, "off") == 0) {
            char device_name[MAX_COMMAND_LENGTH];
            printf("Enter device name: ");
            fgets(device_name, MAX_COMMAND_LENGTH, stdin);

            for (int i = 0; i < num_devices; i++) {
                if (strcmp(devices[i].name, device_name) == 0) {
                    devices[i].status = false;
                    printf("%s turned off.\n", devices[i].name);
                    break;
                }
            }
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}