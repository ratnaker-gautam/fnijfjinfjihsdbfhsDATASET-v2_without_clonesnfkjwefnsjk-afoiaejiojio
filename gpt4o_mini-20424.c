//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_DEVICES 10
#define BUFFER_SIZE 256

typedef enum {
    OFF,
    ON
} DeviceStatus;

typedef struct {
    char name[50];
    DeviceStatus status;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void initializeDevices() {
    strcpy(devices[0].name, "Living Room Light");
    devices[0].status = OFF;
    
    strcpy(devices[1].name, "Thermostat");
    devices[1].status = OFF;

    strcpy(devices[2].name, "Security Camera");
    devices[2].status = OFF;

    deviceCount = 3;
}

void displayDevices() {
    printf("Smart Home Devices:\n");
    for(int i = 0; i < deviceCount; i++) {
        printf("%d. %s - %s\n", i + 1, devices[i].name, devices[i].status == ON ? "ON" : "OFF");
    }
}

void toggleDevice(int deviceIndex) {
    if(deviceIndex < 0 || deviceIndex >= deviceCount) {
        printf("Invalid device index!\n");
        return;
    }
    devices[deviceIndex].status = (devices[deviceIndex].status == OFF) ? ON : OFF;
    printf("%s is now %s.\n", devices[deviceIndex].name, devices[deviceIndex].status == ON ? "ON" : "OFF");
}

void *monitorDevice(void *arg) {
    SmartDevice *device = (SmartDevice *)arg;
    while(1) {
        sleep(5); // Monitoring every 5 seconds
        printf("Monitoring %s: status is %s.\n", device->name, device->status == ON ? "ON" : "OFF");
    }
    return NULL;
}

void startMonitoring() {
    pthread_t threads[MAX_DEVICES];
    for(int i = 0; i < deviceCount; i++) {
        pthread_create(&threads[i], NULL, monitorDevice, (void *)&devices[i]);
    }
    // Detach threads to allow them to run independently
    for(int i = 0; i < deviceCount; i++) {
        pthread_detach(threads[i]);
    }
}

void commandLoop() {
    char command[BUFFER_SIZE];
    int index;

    while(1) {
        printf("Enter device number to toggle (or 'q' to quit): ");
        fgets(command, BUFFER_SIZE, stdin);
        
        if (command[0] == 'q') {
            printf("Exiting...\n");
            break;
        }

        index = atoi(command) - 1;
        toggleDevice(index);
    }
}

int main() {
    initializeDevices();
    displayDevices();
    startMonitoring();
    commandLoop();

    return 0;
}