//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <stdbool.h>

#define NUM_DEVICES 5
#define COMMAND_BUFFER_SIZE 256

typedef enum {
    LIGHT,
    THERMOSTAT,
    DOOR_LOCK,
    ALARM_SYSTEM,
    SPRINKLER
} DeviceType;

typedef struct {
    DeviceType type;
    char name[50];
    bool is_on;
} SmartDevice;

SmartDevice devices[NUM_DEVICES];

void* monitor_device(void* arg) {
    SmartDevice* device = (SmartDevice*)arg;
    while (true) {
        printf("Monitoring %s (%s)... Current State: %s\n", device->name,
               (device->type == LIGHT) ? "Light" :
               (device->type == THERMOSTAT) ? "Thermostat" :
               (device->type == DOOR_LOCK) ? "Door Lock" :
               (device->type == ALARM_SYSTEM) ? "Alarm System" :
               "Sprinkler",
               device->is_on ? "On" : "Off");
        sleep(5);
    }
    return NULL;
}

void initialize_devices() {
    strcpy(devices[0].name, "Living Room Light");
    devices[0].type = LIGHT;
    devices[0].is_on = false;

    strcpy(devices[1].name, "Bedroom Thermostat");
    devices[1].type = THERMOSTAT;
    devices[1].is_on = false;

    strcpy(devices[2].name, "Main Door Lock");
    devices[2].type = DOOR_LOCK;
    devices[2].is_on = true;

    strcpy(devices[3].name, "Home Alarm System");
    devices[3].type = ALARM_SYSTEM;
    devices[3].is_on = false;

    strcpy(devices[4].name, "Garden Sprinkler");
    devices[4].type = SPRINKLER;
    devices[4].is_on = false;
}

void toggle_device(int device_index) {
    devices[device_index].is_on = !devices[device_index].is_on;
    printf("%s is now %s.\n", devices[device_index].name, 
           devices[device_index].is_on ? "On" : "Off");
}

void execute_command(char* command) {
    if (strcmp(command, "exit") == 0) {
        printf("Exiting program.\n");
        exit(0);
    }
    for (int i = 0; i < NUM_DEVICES; i++) {
        if (strstr(command, devices[i].name) != NULL) {
            toggle_device(i);
            return;
        }
    }
    printf("Command not recognized: %s\n", command);
}

int main() {
    pthread_t threads[NUM_DEVICES];

    initialize_devices();

    // Starting monitoring threads for each device
    for (int i = 0; i < NUM_DEVICES; i++) {
        pthread_create(&threads[i], NULL, monitor_device, (void*)&devices[i]);
    }

    char command[COMMAND_BUFFER_SIZE];
    printf("Welcome to Smart Home Automation! Type commands to control your devices.\n");
    printf("Available commands:\n");
    for (int i = 0; i < NUM_DEVICES; i++) {
        printf(" - Toggle %s\n", devices[i].name);
    }
    printf(" - Type 'exit' to quit the program.\n");

    while (true) {
        printf("\nEnter command: ");
        fgets(command, COMMAND_BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        execute_command(command);
    }

    // Joining threads (This is actually unreachable due to the infinite loop above)
    for (int i = 0; i < NUM_DEVICES; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}