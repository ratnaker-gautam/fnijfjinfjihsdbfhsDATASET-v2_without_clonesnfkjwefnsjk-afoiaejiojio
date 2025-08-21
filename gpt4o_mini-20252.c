//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define DEVICE_COUNT 5
#define NAME_LEN 20

typedef enum {
    OFF,
    ON
} State;

typedef struct {
    char name[NAME_LEN];
    State state;
} Device;

Device devices[DEVICE_COUNT];

void* listen_for_commands(void* arg);
void toggle_device(const char* name);
void display_status();

int main() {
    // Initialize devices
    strncpy(devices[0].name, "Living Room Light", NAME_LEN);
    strncpy(devices[1].name, "Kitchen Light", NAME_LEN);
    strncpy(devices[2].name, "Bedroom Fan", NAME_LEN);
    strncpy(devices[3].name, "Garage Door", NAME_LEN);
    strncpy(devices[4].name, "Thermostat", NAME_LEN);

    for (int i = 0; i < DEVICE_COUNT; i++) {
        devices[i].state = OFF;
    }

    pthread_t command_thread;
    pthread_create(&command_thread, NULL, listen_for_commands, NULL);

    // Main loop
    while (1) {
        display_status();
        sleep(5);
    }

    pthread_join(command_thread, NULL);
    return 0;
}

void* listen_for_commands(void* arg) {
    char command[NAME_LEN + 4];
    while (1) {
        printf("Enter command (toggle [device_name]): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "toggle ", 7) == 0) {
            toggle_device(command + 7);
        } else {
            printf("Unknown command. Try again.\n");
        }
    }
    return NULL;
}

void toggle_device(const char* name) {
    for (int i = 0; i < DEVICE_COUNT; i++) {
        if (strcasecmp(devices[i].name, name) == 0) {
            devices[i].state = (devices[i].state == OFF) ? ON : OFF;
            printf("%s is now %s.\n", devices[i].name, (devices[i].state == ON) ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void display_status() {
    printf("\n--- Device Status ---\n");
    for (int i = 0; i < DEVICE_COUNT; i++) {
        printf("%s: %s\n", devices[i].name, (devices[i].state == ON) ? "ON" : "OFF");
    }
    printf("----------------------\n");
}