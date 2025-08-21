//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_DEVICES 10

typedef struct {
    int id;
    int status; // 0 for OFF, 1 for ON
} Device;

Device devices[MAX_DEVICES];

void* control_device(void* arg) {
    Device* device = (Device*)arg;
    while (1) {
        sleep(2); // Simulate some processing delay
        printf("Device %d status is now %s\n", device->id, device->status ? "ON" : "OFF");
    }
    return NULL;
}

void turn_on_device(int id) {
    devices[id].status = 1;
}

void turn_off_device(int id) {
    devices[id].status = 0;
}

void list_devices() {
    printf("Current devices status:\n");
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].status != -1) {
            printf("Device %d: %s\n", devices[i].id, devices[i].status ? "ON" : "OFF");
        }
    }
}

int main() {
    pthread_t threads[MAX_DEVICES];
    
    // Initialize devices
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i] = (Device){.id = i, .status = 0}; // Start all devices OFF
        pthread_create(&threads[i], NULL, control_device, (void*)&devices[i]);
    }
    
    char command[50];
    int device_id;

    printf("Smart Home Automation System\n");
    printf("Commands: ON <device_id>, OFF <device_id>, LIST, EXIT\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        
        if (sscanf(command, "ON %d", &device_id) == 1) {
            if (device_id >= 0 && device_id < MAX_DEVICES) {
                turn_on_device(device_id);
                printf("Device %d turned ON.\n", device_id);
            } else {
                printf("Invalid device ID.\n");
            }
        } else if (sscanf(command, "OFF %d", &device_id) == 1) {
            if (device_id >= 0 && device_id < MAX_DEVICES) {
                turn_off_device(device_id);
                printf("Device %d turned OFF.\n", device_id);
            } else {
                printf("Invalid device ID.\n");
            }
        } else if (strncmp(command, "LIST", 4) == 0) {
            list_devices();
        } else if (strncmp(command, "EXIT", 4) == 0) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Unknown command. Try ON <id>, OFF <id>, LIST, or EXIT.\n");
        }
    }

    // Clean up
    for (int i = 0; i < MAX_DEVICES; i++) {
        pthread_cancel(threads[i]); // Terminate the threads (not recommended in production)
    }

    return 0;
}