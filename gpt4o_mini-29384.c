//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 30

typedef enum {
    OFF,
    ON
} DeviceState;

typedef struct {
    char name[NAME_LENGTH];
    DeviceState state;
    pthread_mutex_t lock;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int device_count = 0;

void initializeDevice(char *name) {
    if (device_count < MAX_DEVICES) {
        strcpy(devices[device_count].name, name);
        devices[device_count].state = OFF;
        pthread_mutex_init(&devices[device_count].lock, NULL);
        device_count++;
    } else {
        printf("Device limit reached!\n");
    }
}

void toggleDevice(char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            pthread_mutex_lock(&devices[i].lock);
            devices[i].state = (devices[i].state == ON) ? OFF : ON;
            printf("Device %s is now %s\n", devices[i].name, (devices[i].state == ON) ? "ON" : "OFF");
            pthread_mutex_unlock(&devices[i].lock);
            return;
        }
    }
    printf("Device %s not found!\n", name);
}

void statusCheck() {
    printf("Current devices status:\n");
    for (int i = 0; i < device_count; i++) {
        printf("%s: %s\n", devices[i].name, (devices[i].state == ON) ? "ON" : "OFF");
    }
}

void *autoTurnOn(void *arg) {
    char *device_name = (char *)arg;
    sleep(10); // Wait for 10 seconds before turning on the device
    toggleDevice(device_name);
    return NULL;
}

void scheduleDevice(char *name) {
    pthread_t thread;
    pthread_create(&thread, NULL, autoTurnOn, (void *)name);
    pthread_detach(thread); // Detach thread to avoid memory leak
}

int main() {
    int choice;
    char name[NAME_LENGTH];

    initializeDevice("Light");
    initializeDevice("Fan");
    initializeDevice("Thermostat");
    
    while (1) {
        printf("\nSmart Home Automation System\n");
        printf("1. Toggle Device\n");
        printf("2. Check Status\n");
        printf("3. Schedule Device to Turn On in 10 seconds\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter device name to toggle: ");
                scanf("%s", name);
                toggleDevice(name);
                break;
            case 2:
                statusCheck();
                break;
            case 3:
                printf("Enter device name to schedule: ");
                scanf("%s", name);
                scheduleDevice(name);
                break;
            case 4:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}