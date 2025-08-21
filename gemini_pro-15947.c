//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char *name;
    int state;
} device;

device devices[] = {
    {"Light 1", 0},
    {"Light 2", 0},
    {"Light 3", 0},
    {"Fan 1", 0},
    {"Fan 2", 0},
    {"AC 1", 0},
    {"AC 2", 0},
    {"TV 1", 0},
    {"TV 2", 0},
    {"Computer 1", 0},
    {"Computer 2", 0},
    {"Water Heater 1", 0},
    {"Water Heater 2", 0},
    {"Washing Machine 1", 0},
    {"Washing Machine 2", 0},
    {"Dryer 1", 0},
    {"Dryer 2", 0},
    {"Door Lock 1", 0},
    {"Door Lock 2", 0},
    {"Window 1", 0},
    {"Window 2", 0},
    {"Curtain 1", 0},
    {"Curtain 2", 0}
};

int num_devices = sizeof(devices) / sizeof(device);

void print_devices() {
    for (int i = 0; i < num_devices; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].state ? "on" : "off");
    }
}

void toggle_device(int index) {
    devices[index].state = !devices[index].state;
}

int main() {
    srand(time(NULL));

    while (1) {
        int index = rand() % num_devices;
        toggle_device(index);
        print_devices();
    }

    return 0;
}