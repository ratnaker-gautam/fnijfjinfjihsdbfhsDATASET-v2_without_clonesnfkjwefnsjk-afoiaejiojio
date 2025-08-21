//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_DEVICES 10
#define DEVICE_NAME_LENGTH 50

typedef enum {
    OFF,
    ON
} DeviceStatus;

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    DeviceStatus status;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;
pthread_mutex_t lock;

void initialize_devices() {
    pthread_mutex_lock(&lock);
    strcpy(devices[0].name, "Living Room Light");
    devices[0].status = OFF;

    strcpy(devices[1].name, "Thermostat");
    devices[1].status = OFF;

    strcpy(devices[2].name, "Security Camera");
    devices[2].status = OFF;

    deviceCount = 3;
    pthread_mutex_unlock(&lock);
}

void toggle_device(int index) {
    pthread_mutex_lock(&lock);
    devices[index].status = (devices[index].status == ON) ? OFF : ON;
    pthread_mutex_unlock(&lock);
}

void display_devices() {
    pthread_mutex_lock(&lock);
    printf("\nSmart Home Devices:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("%d. %s - %s\n", i + 1, devices[i].name,
               devices[i].status == ON ? "ON" : "OFF");
    }
    pthread_mutex_unlock(&lock);
}

void *monitor_devices(void *arg) {
    while (1) {
        display_devices();
        sleep(5);
    }
    return NULL;
}

void control_device(int index) {
    if (index < 0 || index >= deviceCount) {
        printf("Invalid device number!\n");
        return;
    }
    toggle_device(index);
    printf("%s toggled to %s.\n", devices[index].name,
           devices[index].status == ON ? "ON" : "OFF");
}

int main() {
    pthread_t monitorThread;
    pthread_mutex_init(&lock, NULL);
    initialize_devices();

    if (pthread_create(&monitorThread, NULL, monitor_devices, NULL) != 0) {
        fprintf(stderr, "Error creating thread.\n");
        return 1;
    }

    char command[50];
    while (1) {
        printf("\nEnter a command (toggle <device_num> or exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting program...\n");
            break;
        } else if (strncmp(command, "toggle", 6) == 0) {
            int device_num = atoi(&command[7]);
            control_device(device_num - 1);  // Adjust for 0-based index
        } else {
            printf("Unknown command.\n");
        }
    }

    pthread_cancel(monitorThread);
    pthread_join(monitorThread, NULL);
    pthread_mutex_destroy(&lock);
    return 0;
}