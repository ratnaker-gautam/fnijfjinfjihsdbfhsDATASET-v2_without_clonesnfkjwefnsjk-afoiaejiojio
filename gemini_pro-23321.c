//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>

#define MAX_DEVICES 10

typedef struct {
    char name[32];
    int type; // 0 = light, 1 = fan, 2 = thermostat
    int state; // 0 = off, 1 = on
} device_t;

device_t devices[MAX_DEVICES];
int num_devices = 0;

void add_device(char *name, int type) {
    if (num_devices >= MAX_DEVICES) {
        printf("Error: Too many devices\n");
        return;
    }

    strcpy(devices[num_devices].name, name);
    devices[num_devices].type = type;
    devices[num_devices].state = 0;
    num_devices++;
}

void print_devices() {
    for (int i = 0; i < num_devices; i++) {
        printf("%s: ", devices[i].name);
        switch (devices[i].type) {
            case 0:
                printf("Light");
                break;
            case 1:
                printf("Fan");
                break;
            case 2:
                printf("Thermostat");
                break;
        }
        if (devices[i].state == 0) {
            printf(" Off");
        } else {
            printf(" On");
        }
        printf("\n");
    }
}

void turn_on(char *name) {
    for (int i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = 1;
            printf("%s turned on\n", name);
            return;
        }
    }

    printf("Error: Device not found\n");
}

void turn_off(char *name) {
    for (int i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = 0;
            printf("%s turned off\n", name);
            return;
        }
    }

    printf("Error: Device not found\n");
}

int main() {
    add_device("Living Room Light", 0);
    add_device("Bedroom Fan", 1);
    add_device("Kitchen Thermostat", 2);

    print_devices();

    turn_on("Living Room Light");
    turn_off("Bedroom Fan");

    print_devices();

    return 0;
}