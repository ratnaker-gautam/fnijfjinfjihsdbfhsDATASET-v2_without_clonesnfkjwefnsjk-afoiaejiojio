//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_DEVICES 10
#define DEVICE_NAME_SIZE 50

typedef struct {
    char name[DEVICE_NAME_SIZE];
    int is_on;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int device_count = 0;
pthread_mutex_t lock;

void initialize_devices() {
    pthread_mutex_lock(&lock);
    strcpy(devices[0].name, "Living Room Light");
    devices[0].is_on = 0;

    strcpy(devices[1].name, "Kitchen Light");
    devices[1].is_on = 0;

    strcpy(devices[2].name, "Hallway Light");
    devices[2].is_on = 0;

    strcpy(devices[3].name, "Thermostat");
    devices[3].is_on = 0;

    strcpy(devices[4].name, "Smart Door Lock");
    devices[4].is_on = 0;

    device_count = 5;
    pthread_mutex_unlock(&lock);
}

void list_devices() {
    pthread_mutex_lock(&lock);
    printf("\nAvailable Smart Devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf("%d. %s - %s\n", i + 1, devices[i].name, devices[i].is_on ? "ON" : "OFF");
    }
    pthread_mutex_unlock(&lock);
}

void toggle_device(int index) {
    pthread_mutex_lock(&lock);
    if (index < 0 || index >= device_count) {
        printf("Invalid device index!\n");
        pthread_mutex_unlock(&lock);
        return;
    }
    devices[index].is_on = !devices[index].is_on;
    printf("Device \"%s\" is now %s.\n", devices[index].name, devices[index].is_on ? "ON" : "OFF");
    pthread_mutex_unlock(&lock);
}

void organize_event(const char* command) {
    if (strcmp(command, "greet") == 0) {
        printf("Hello! Welcome to your smart home.\n");
    } else if (strcmp(command, "night") == 0) {
        printf("Good night! Turning off all devices...\n");
        for (int i = 0; i < device_count; i++) {
            devices[i].is_on = 0;
        }
        printf("All devices turned off.\n");
    } else if (strcmp(command, "morning") == 0) {
        printf("Good morning! Turning on kitchen light...\n");
        devices[1].is_on = 1; // Kitchen Light
        printf("Kitchen light is turned on.\n");
    } else {
        printf("Unknown command: %s\n", command);
    }
}

void run_smart_home_interface() {
    char command[100];
    while (1) {
        printf("\nEnter command (list, toggle <index>, event <event_name>, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "list") == 0) {
            list_devices();
        } else if (strncmp(command, "toggle ", 7) == 0) {
            int index = atoi(&command[7]) - 1;
            toggle_device(index);
        } else if (strncmp(command, "event ", 6) == 0) {
            organize_event(&command[6]);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting smart home interface...\n");
            break;
        } else {
            printf("Invalid command!\n");
        }
    }
}

int main() {
    pthread_mutex_init(&lock, NULL);
    initialize_devices();
    run_smart_home_interface();
    pthread_mutex_destroy(&lock);
    return 0;
}