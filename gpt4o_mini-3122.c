//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define MAX_USERS 5

typedef enum {
    OFF,
    ON
} DeviceState;

typedef struct {
    char name[20];
    DeviceState state;
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;
pthread_mutex_t lock;

void* user_interaction(void* arg) {
    int user_id = *((int*)arg);
    char command[50];
    int device_id;

    while (1) {
        printf("User %d, enter command (on/off/status <device_id> or exit): ", user_id);
        fgets(command, sizeof(command), stdin);

        if (strncmp(command, "exit", 4) == 0) {
            printf("User %d has exited.\n", user_id);
            pthread_exit(NULL);
        }

        if (sscanf(command, "status %d", &device_id) == 1) {
            pthread_mutex_lock(&lock);
            if (device_id >= 0 && device_id < device_count) {
                printf("Device %s is currently %s.\n", devices[device_id].name, devices[device_id].state == ON ? "ON" : "OFF");
            } else {
                printf("Device ID out of range.\n");
            }
            pthread_mutex_unlock(&lock);
        } else if (sscanf(command, "on %d", &device_id) == 1) {
            pthread_mutex_lock(&lock);
            if (device_id >= 0 && device_id < device_count) {
                devices[device_id].state = ON;
                printf("User %d turned on device %s.\n", user_id, devices[device_id].name);
            } else {
                printf("Device ID out of range.\n");
            }
            pthread_mutex_unlock(&lock);
        } else if (sscanf(command, "off %d", &device_id) == 1) {
            pthread_mutex_lock(&lock);
            if (device_id >= 0 && device_id < device_count) {
                devices[device_id].state = OFF;
                printf("User %d turned off device %s.\n", user_id, devices[device_id].name);
            } else {
                printf("Device ID out of range.\n");
            }
            pthread_mutex_unlock(&lock);
        } else {
            printf("Invalid command.\n");
        }
    }
}

void setup_devices() {
    strcpy(devices[0].name, "Living Room Light");
    devices[0].state = OFF;
    strcpy(devices[1].name, "Kitchen Light");
    devices[1].state = OFF;
    strcpy(devices[2].name, "Bathroom Fan");
    devices[2].state = OFF;
    strcpy(devices[3].name, "Thermostat");
    devices[3].state = OFF;
    strcpy(devices[4].name, "Garage Door");
    devices[4].state = OFF;

    device_count = 5;
}

int main() {
    setup_devices();
    pthread_mutex_init(&lock, NULL);
    
    int user_ids[MAX_USERS];
    pthread_t user_threads[MAX_USERS];

    for (int i = 0; i < MAX_USERS; i++) {
        user_ids[i] = i + 1; // User IDs 1 to MAX_USERS
        pthread_create(&user_threads[i], NULL, user_interaction, &user_ids[i]);
    }

    for (int i = 0; i < MAX_USERS; i++) {
        pthread_join(user_threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}