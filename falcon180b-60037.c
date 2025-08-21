//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 80
#define MAX_DEVICE_COUNT 10

typedef struct {
    char name[MAX_COMMAND_LENGTH];
    char ip_address[MAX_COMMAND_LENGTH];
    int port;
} device_t;

int device_count = 0;
device_t devices[MAX_DEVICE_COUNT];

void add_device(char* name, char* ip_address, int port) {
    if (device_count >= MAX_DEVICE_COUNT) {
        printf("Error: Maximum device count reached.\n");
        return;
    }

    strcpy(devices[device_count].name, name);
    strcpy(devices[device_count].ip_address, ip_address);
    devices[device_count].port = port;

    device_count++;
}

int find_device_index(char* name) {
    int i;

    for (i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void turn_on_device(char* name) {
    int device_index = find_device_index(name);

    if (device_index == -1) {
        printf("Error: Device not found.\n");
        return;
    }

    char command[MAX_COMMAND_LENGTH];
    sprintf(command, "turn on %s", name);
    system(command);
}

void turn_off_device(char* name) {
    int device_index = find_device_index(name);

    if (device_index == -1) {
        printf("Error: Device not found.\n");
        return;
    }

    char command[MAX_COMMAND_LENGTH];
    sprintf(command, "turn off %s", name);
    system(command);
}

void set_temperature(char* name, int temperature) {
    int device_index = find_device_index(name);

    if (device_index == -1) {
        printf("Error: Device not found.\n");
        return;
    }

    char command[MAX_COMMAND_LENGTH];
    sprintf(command, "set temperature %s %d", name, temperature);
    system(command);
}

int main() {
    add_device("Living Room Lamp", "192.168.1.2", 8080);
    add_device("Bedroom Fan", "192.168.1.3", 8081);
    add_device("Kitchen Light", "192.168.1.4", 8082);

    turn_on_device("Living Room Lamp");
    turn_off_device("Bedroom Fan");
    set_temperature("Kitchen Light", 25);

    return 0;
}