//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_DEVICES 10

typedef struct {
    char name[20];
    bool is_on;
} Device;

Device devices[MAX_DEVICES];
int num_devices = 0;

void add_device(char* name) {
    if (num_devices >= MAX_DEVICES) {
        printf("Sorry, you have too many devices!\n");
        return;
    }
    strcpy(devices[num_devices].name, name);
    devices[num_devices].is_on = false;
    num_devices++;
}

void remove_device(char* name) {
    int i;
    for (i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            num_devices--;
            break;
        }
    }
}

void turn_on_device(char* name) {
    int i;
    for (i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].is_on = true;
            printf("%s is now on.\n", name);
            return;
        }
    }
    printf("Sorry, I couldn't find %s.\n", name);
}

void turn_off_device(char* name) {
    int i;
    for (i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].is_on = false;
            printf("%s is now off.\n", name);
            return;
        }
    }
    printf("Sorry, I couldn't find %s.\n", name);
}

void print_status() {
    printf("Current status:\n");
    int i;
    for (i = 0; i < num_devices; i++) {
        if (devices[i].is_on) {
            printf("%s is on\n", devices[i].name);
        } else {
            printf("%s is off\n", devices[i].name);
        }
    }
}

int main() {
    add_device("Living Room Lamp");
    add_device("Bedroom Lamp");
    add_device("Kitchen Light");
    print_status();
    turn_on_device("Living Room Lamp");
    turn_off_device("Bedroom Lamp");
    print_status();
    remove_device("Kitchen Light");
    print_status();
    turn_on_device("Bedroom Lamp");
    print_status();
    return 0;
}