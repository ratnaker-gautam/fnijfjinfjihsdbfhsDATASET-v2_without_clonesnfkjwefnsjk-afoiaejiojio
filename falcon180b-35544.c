//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_DEVICES 5
#define MAX_COMMANDS 10

typedef struct {
    char name[50];
    int id;
} device;

void add_device(device *devices, int num_devices, char *name, int id) {
    int i;
    for(i=0; i<num_devices; i++) {
        if(strcmp(devices[i].name, name) == 0) {
            printf("Device %s already exists.\n", name);
            return;
        }
    }
    strcpy(devices[num_devices].name, name);
    devices[num_devices].id = id;
    num_devices++;
}

void remove_device(device *devices, int num_devices, char *name) {
    int i;
    for(i=0; i<num_devices; i++) {
        if(strcmp(devices[i].name, name) == 0) {
            num_devices--;
            memmove(&devices[i], &devices[i+1], sizeof(device)*(num_devices-i-1));
            break;
        }
    }
}

void print_devices(device *devices, int num_devices) {
    int i;
    for(i=0; i<num_devices; i++) {
        printf("%s (%d)\n", devices[i].name, devices[i].id);
    }
}

void execute_command(device *devices, int num_devices, char *command) {
    int i, j;
    for(i=0; i<num_devices; i++) {
        for(j=0; j<MAX_COMMANDS; j++) {
            if(strcmp(devices[i].name, command) == 0) {
                printf("Executing command %d for device %s\n", j, devices[i].name);
                break;
            }
        }
    }
}

int main() {
    device devices[MAX_DEVICES];
    int num_devices = 0;

    add_device(devices, num_devices, "Living Room Light", 1);
    add_device(devices, num_devices, "Bedroom Light", 2);
    add_device(devices, num_devices, "Kitchen Light", 3);

    print_devices(devices, num_devices);

    execute_command(devices, num_devices, "Living Room Light");
    execute_command(devices, num_devices, "Bedroom Light");
    execute_command(devices, num_devices, "Kitchen Light");

    remove_device(devices, num_devices, "Bedroom Light");

    print_devices(devices, num_devices);

    return 0;
}