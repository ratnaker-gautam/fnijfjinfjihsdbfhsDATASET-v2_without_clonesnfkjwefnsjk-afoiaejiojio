//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_DEVICES 10
#define DEVICE_NAME_LEN 50
#define CONTROL_LEN 50

typedef struct {
    char name[DEVICE_NAME_LEN];
    int status; // 0 - off, 1 - on
    pthread_mutex_t lock;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void initializeDevice(const char *name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, DEVICE_NAME_LEN);
        devices[deviceCount].status = 0; // off
        pthread_mutex_init(&devices[deviceCount].lock, NULL);
        deviceCount++;
    } else {
        printf("Device limit reached.\n");
    }
}

void toggleDevice(const char *name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            pthread_mutex_lock(&devices[i].lock);
            devices[i].status = !devices[i].status;
            const char* status = devices[i].status ? "ON" : "OFF";
            printf("%s: turned %s\n", devices[i].name, status);
            pthread_mutex_unlock(&devices[i].lock);
            return;
        }
    }
    printf("Device not found: %s\n", name);
}

void checkStatus(const char *name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            pthread_mutex_lock(&devices[i].lock);
            const char* status = devices[i].status ? "ON" : "OFF";
            printf("%s is currently %s\n", devices[i].name, status);
            pthread_mutex_unlock(&devices[i].lock);
            return;
        }
    }
    printf("Device not found: %s\n", name);
}

void listDevices() {
    printf("Registered Smart Devices:\n");
    for (int i = 0; i < deviceCount; i++) {
        const char* status = devices[i].status ? "ON" : "OFF";
        printf("%s - Status: %s\n", devices[i].name, status);
    }
}

void* motionDetector(void* arg) {
    char* deviceName = (char*) arg;
    while (1) {
        sleep(rand() % 5 + 1); // Simulate random motion detection
        printf("Motion detected by %s!\n", deviceName);
        toggleDevice(deviceName);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    
    initializeDevice("Living Room Light");
    initializeDevice("Bedroom Light");
    initializeDevice("Kitchen Thermostat");
    initializeDevice("Security Camera");

    pthread_t motionThreads[MAX_DEVICES];

    for (int i = 0; i < deviceCount; i++) {
        pthread_create(&motionThreads[i], NULL, motionDetector, (void*)devices[i].name);
    }

    int choice;
    char input[DEVICE_NAME_LEN];

    while (1) {
        printf("\nSmart Home Control Menu:\n");
        printf("1. Toggle Device\n");
        printf("2. Check Device Status\n");
        printf("3. List All Devices\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar();  // Clear newline character from input buffer

        switch (choice) {
            case 1:
                printf("Enter device name to toggle: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = 0; // Remove newline character
                toggleDevice(input);
                break;
            case 2:
                printf("Enter device name to check status: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = 0; // Remove newline character
                checkStatus(input);
                break;
            case 3:
                listDevices();
                break;
            case 4:
                for (int i = 0; i < deviceCount; i++) {
                    pthread_cancel(motionThreads[i]);
                    pthread_join(motionThreads[i], NULL);
                }
                printf("Exiting the smart home control.\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}