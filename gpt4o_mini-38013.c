//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define DEVICE_NAME_LEN 50

// Enum for device status
typedef enum {
    OFF,
    ON
} DeviceStatus;

// Structure to represent a smart device
typedef struct {
    char name[DEVICE_NAME_LEN];
    DeviceStatus status;
    pthread_mutex_t lock; // Lock for thread safety
} SmartDevice;

// Function prototypes
void initialize_device(SmartDevice *device, const char *name);
void toggle_device(SmartDevice *device);
void print_device_status(SmartDevice *device);
void *monitor_device(void *arg);

int main() {
    // Array of smart devices
    SmartDevice devices[MAX_DEVICES];
    pthread_t threads[MAX_DEVICES];

    // Initialization of devices
    for (int i = 0; i < MAX_DEVICES; i++) {
        char name[DEVICE_NAME_LEN];
        snprintf(name, DEVICE_NAME_LEN, "Device_%d", i + 1);
        initialize_device(&devices[i], name);
    }

    // Start monitoring threads for each device
    for (int i = 0; i < MAX_DEVICES; i++) {
        pthread_create(&threads[i], NULL, monitor_device, (void *)&devices[i]);
    }

    // Main control loop
    char command[100];
    while (1) {
        printf("Enter command (toggle <device_number> / status <device_number> / exit): ");
        fgets(command, sizeof(command), stdin);
        char action[10];
        int device_num;

        if (sscanf(command, "%s %d", action, &device_num) < 2) {
            printf("Invalid command.\n");
            continue;
        }

        if (strcmp(action, "toggle") == 0 && device_num > 0 && device_num <= MAX_DEVICES) {
            toggle_device(&devices[device_num - 1]);
        } else if (strcmp(action, "status") == 0 && device_num > 0 && device_num <= MAX_DEVICES) {
            print_device_status(&devices[device_num - 1]);
        } else if (strcmp(action, "exit") == 0) {
            break;
        } else {
            printf("Invalid device number or command.\n");
        }
    }

    // Clean up and exit
    for (int i = 0; i < MAX_DEVICES; i++) {
        pthread_cancel(threads[i]);
        pthread_join(threads[i], NULL);
        pthread_mutex_destroy(&devices[i].lock);
    }

    return 0;
}

void initialize_device(SmartDevice *device, const char *name) {
    strncpy(device->name, name, DEVICE_NAME_LEN);
    device->status = OFF;
    pthread_mutex_init(&device->lock, NULL);
}

void toggle_device(SmartDevice *device) {
    pthread_mutex_lock(&device->lock);
    device->status = (device->status == OFF) ? ON : OFF;
    printf("%s is now %s.\n", device->name, (device->status == ON) ? "ON" : "OFF");
    pthread_mutex_unlock(&device->lock);
}

void print_device_status(SmartDevice *device) {
    pthread_mutex_lock(&device->lock);
    printf("Status of %s: %s\n", device->name, (device->status == ON) ? "ON" : "OFF");
    pthread_mutex_unlock(&device->lock);
}

void *monitor_device(void *arg) {
    SmartDevice *device = (SmartDevice *)arg;
    while (1) {
        // Simulating periodic device checks
        sleep(5);
        pthread_mutex_lock(&device->lock);
        printf("Checking status of %s: current status is %s.\n", device->name, (device->status == ON) ? "ON" : "OFF");
        pthread_mutex_unlock(&device->lock);
    }
    return NULL; // not actually reached due to infinite loop
}