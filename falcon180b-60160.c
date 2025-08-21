//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[20];
    int status;
} Device;

Device devices[10];

void init() {
    int i;
    for(i=0;i<10;i++) {
        devices[i].status = 0;
    }
}

void set_device_name(int index, char* name) {
    strcpy(devices[index].name, name);
}

void set_device_status(int index, int status) {
    devices[index].status = status;
}

void print_devices() {
    int i;
    for(i=0;i<10;i++) {
        printf("%s: %d\n", devices[i].name, devices[i].status);
    }
}

int main() {
    init();
    set_device_name(0, "Living Room Light");
    set_device_status(0, 1);
    set_device_name(1, "Bedroom Fan");
    set_device_status(1, 0);
    set_device_name(2, "Kitchen TV");
    set_device_status(2, 1);
    set_device_name(3, "Bathroom Heater");
    set_device_status(3, 0);
    set_device_name(4, "Garage Door");
    set_device_status(4, 1);
    set_device_name(5, "Front Door Lock");
    set_device_status(5, 0);
    set_device_name(6, "Back Door Lock");
    set_device_status(6, 0);
    set_device_name(7, "Living Room TV");
    set_device_status(7, 0);
    set_device_name(8, "Bedroom Light");
    set_device_status(8, 0);
    set_device_name(9, "Kitchen Light");
    set_device_status(9, 0);
    print_devices();
    return 0;
}