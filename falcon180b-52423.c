//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define MAX_DEVICES 10

typedef struct {
    char name[50];
    bool is_on;
    int brightness;
} device_t;

device_t devices[MAX_DEVICES];
int num_devices;

void add_device(char* name) {
    if (num_devices >= MAX_DEVICES) {
        printf("Error: Maximum number of devices reached.\n");
        return;
    }
    strcpy(devices[num_devices].name, name);
    devices[num_devices].is_on = false;
    devices[num_devices].brightness = 0;
    num_devices++;
}

void remove_device(int index) {
    if (index < 0 || index >= num_devices) {
        printf("Error: Invalid device index.\n");
        return;
    }
    num_devices--;
    for (int i = index; i < num_devices; i++) {
        strcpy(devices[i].name, devices[i+1].name);
        devices[i].is_on = devices[i+1].is_on;
        devices[i].brightness = devices[i+1].brightness;
    }
}

void toggle_device(char* name) {
    for (int i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].is_on =!devices[i].is_on;
            printf("Device %s toggled.\n", name);
            return;
        }
    }
    printf("Error: Device not found.\n");
}

void set_brightness(char* name, int value) {
    for (int i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].brightness = value;
            printf("Device %s brightness set to %d.\n", name, value);
            return;
        }
    }
    printf("Error: Device not found.\n");
}

void print_devices() {
    printf("Devices:\n");
    for (int i = 0; i < num_devices; i++) {
        printf("%s (%s)\n", devices[i].name, devices[i].is_on? "on" : "off");
    }
}

int main() {
    srand(time(NULL));
    num_devices = 0;
    add_device("Living Room Lamp");
    add_device("Bedroom Lamp");
    print_devices();
    toggle_device("Living Room Lamp");
    set_brightness("Bedroom Lamp", 50);
    print_devices();
    remove_device(1);
    print_devices();
    return 0;
}