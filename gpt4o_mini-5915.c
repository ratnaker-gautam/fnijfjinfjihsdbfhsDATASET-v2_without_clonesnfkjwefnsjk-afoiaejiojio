//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define NUM_DEVICES 3
#define SLEEP_INTERVAL 5

typedef enum {OFF, ON} DeviceState;

typedef struct {
    char name[20];
    DeviceState state;
    pthread_mutex_t lock;
} SmartDevice;

SmartDevice devices[NUM_DEVICES];

// Function to toggle the device state
void* toggle_device(void* arg) {
    SmartDevice* device = (SmartDevice*)arg;
    while (1) {
        pthread_mutex_lock(&device->lock);
        
        // Toggle the device state
        device->state = (device->state == OFF) ? ON : OFF;
        printf("%s is now %s\n", device->name, device->state == ON ? "ON" : "OFF");

        pthread_mutex_unlock(&device->lock);
        sleep(SLEEP_INTERVAL);
    }
    return NULL;
}

// Function to monitor devices
void* monitor_device(void* arg) {
    SmartDevice* device = (SmartDevice*)arg;
    while (1) {
        pthread_mutex_lock(&device->lock);
        
        // Log device status
        printf("Monitoring %s: Status is %s\n", device->name, device->state == ON ? "ON" : "OFF");

        pthread_mutex_unlock(&device->lock);
        sleep(SLEEP_INTERVAL);
    }
    return NULL;
}

// Function to initialize devices
void initialize_devices() {
    strcpy(devices[0].name, "Living Room Light");
    devices[0].state = OFF;
    pthread_mutex_init(&devices[0].lock, NULL);

    strcpy(devices[1].name, "Thermostat");
    devices[1].state = OFF;
    pthread_mutex_init(&devices[1].lock, NULL);
    
    strcpy(devices[2].name, "Security Camera");
    devices[2].state = OFF;
    pthread_mutex_init(&devices[2].lock, NULL);
}

int main() {
    pthread_t toggle_threads[NUM_DEVICES];
    pthread_t monitor_threads[NUM_DEVICES];

    initialize_devices();

    for (int i = 0; i < NUM_DEVICES; i++) {
        pthread_create(&toggle_threads[i], NULL, toggle_device, (void*)&devices[i]);
        pthread_create(&monitor_threads[i], NULL, monitor_device, (void*)&devices[i]);
    }

    // Joining threads (this will not be reached in this example)
    for (int i = 0; i < NUM_DEVICES; i++) {
        if(pthread_join(toggle_threads[i], NULL) != 0) {
            fprintf(stderr, "Error joining toggle thread %d\n", i);
            return 1;
        }

        if(pthread_join(monitor_threads[i], NULL) != 0) {
            fprintf(stderr, "Error joining monitor thread %d\n", i);
            return 1;
        }
    }

    // Clean up mutexes (will not actually reach due to infinite loops)
    for (int i = 0; i < NUM_DEVICES; i++) {
        pthread_mutex_destroy(&devices[i].lock);
    }

    return 0;
}