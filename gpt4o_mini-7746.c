//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_DEVICES 100
#define DEVICE_NAME_LEN 50

typedef enum {
    DEVICE_OFF,
    DEVICE_ON
} DeviceState;

typedef struct {
    char name[DEVICE_NAME_LEN];
    DeviceState state;
    pthread_mutex_t lock;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int device_count = 0;

void init_device(SmartDevice *device, const char *name) {
    strncpy(device->name, name, DEVICE_NAME_LEN);
    device->state = DEVICE_OFF;
    pthread_mutex_init(&device->lock, NULL);
}

void turn_on_device(SmartDevice *device) {
    pthread_mutex_lock(&device->lock);
    device->state = DEVICE_ON;
    printf("Device %s is now ON.\n", device->name);
    pthread_mutex_unlock(&device->lock);
}

void turn_off_device(SmartDevice *device) {
    pthread_mutex_lock(&device->lock);
    device->state = DEVICE_OFF;
    printf("Device %s is now OFF.\n", device->name);
    pthread_mutex_unlock(&device->lock);
}

void display_device_status(SmartDevice *device) {
    pthread_mutex_lock(&device->lock);
    const char *state_str = (device->state == DEVICE_ON) ? "ON" : "OFF";
    printf("Device %s is currently %s.\n", device->name, state_str);
    pthread_mutex_unlock(&device->lock);
}

void *monitor_device(void *arg) {
    SmartDevice *device = (SmartDevice *)arg;
    while(1) {
        display_device_status(device);
        sleep(2); // Check status every 2 seconds
    }
    return NULL;
}

void add_device(const char *name) {
    if (device_count >= MAX_DEVICES) {
        printf("Max device limit reached.\n");
        return;
    }
    init_device(&devices[device_count], name);
    pthread_t thread;
    pthread_create(&thread, NULL, monitor_device, (void *)&devices[device_count]);
    pthread_detach(thread);
    device_count++;
}

SmartDevice* find_device(const char *name) {
    for(int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            return &devices[i];
        }
    }
    return NULL;
}

int main() {
    // Sample smart home setup
    add_device("Living Room Light");
    add_device("Kitchen Light");
    add_device("Garage Door");

    char command[100];
    printf("Smart Home Automation System\n");
    printf("Commands: ON <Device> | OFF <Device> | STATUS <Device> | EXIT\n");

    while(1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        char *action = strtok(command, " ");
        char *device_name = strtok(NULL, " ");

        if (strcmp(action, "ON") == 0 && device_name) {
            SmartDevice *device = find_device(device_name);
            if (device) {
                turn_on_device(device);
            } else {
                printf("Device %s not found.\n", device_name);
            }
        } else if (strcmp(action, "OFF") == 0 && device_name) {
            SmartDevice *device = find_device(device_name);
            if (device) {
                turn_off_device(device);
            } else {
                printf("Device %s not found.\n", device_name);
            }
        } else if (strcmp(action, "STATUS") == 0 && device_name) {
            SmartDevice *device = find_device(device_name);
            if (device) {
                display_device_status(device);
            } else {
                printf("Device %s not found.\n", device_name);
            }
        } else if (strcmp(action, "EXIT") == 0) {
            printf("Exiting Smart Home Automation.\n");
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    // Cleanup resources
    for(int i = 0; i < device_count; i++) {
        pthread_mutex_destroy(&devices[i].lock);
    }

    return 0;
}