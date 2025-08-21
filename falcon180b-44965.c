//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10

typedef struct {
    char name[20];
    int status;
} device;

device devices[MAX_DEVICES];

void add_device(char* name) {
    int i = 0;
    while (i < MAX_DEVICES && devices[i].name[0]!= '\0') {
        i++;
    }
    strcpy(devices[i].name, name);
    devices[i].status = 0;
}

void remove_device(char* name) {
    int i = 0;
    while (i < MAX_DEVICES && devices[i].name[0]!= '\0') {
        if (strcmp(devices[i].name, name) == 0) {
            memset(devices[i].name, 0, strlen(devices[i].name));
            devices[i].status = 0;
            break;
        }
        i++;
    }
}

void toggle_device(char* name) {
    int i = 0;
    while (i < MAX_DEVICES && devices[i].name[0]!= '\0') {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status =!devices[i].status;
            break;
        }
        i++;
    }
}

void print_devices() {
    int i = 0;
    while (i < MAX_DEVICES && devices[i].name[0]!= '\0') {
        printf("%s: %s\n", devices[i].name, devices[i].status? "On" : "Off");
        i++;
    }
}

int main() {
    add_device("Living Room Light");
    add_device("Bedroom Light");
    add_device("Kitchen Light");
    add_device("TV");
    add_device("Air Conditioner");

    print_devices();

    toggle_device("Living Room Light");
    toggle_device("Bedroom Light");
    toggle_device("Kitchen Light");

    print_devices();

    remove_device("Bedroom Light");

    print_devices();

    return 0;
}