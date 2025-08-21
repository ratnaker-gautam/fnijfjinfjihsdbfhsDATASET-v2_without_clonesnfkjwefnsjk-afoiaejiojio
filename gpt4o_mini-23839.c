//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_SENSORS 10
#define BUFFER_SIZE 256

typedef struct {
    char name[30];
    int status; // 1 for ON, 0 for OFF
} Device;

Device smartHome[MAX_SENSORS];
int deviceCount = 0;

pthread_mutex_t lock;

void* monitorSensors(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        for (int i = 0; i < deviceCount; i++) {
            if (strcmp(smartHome[i].name, "MotionSensor") == 0 && smartHome[i].status == 1) {
                printf("Alert: Motion detected! Activating security system...\n");
            }
            if (strcmp(smartHome[i].name, "TemperatureSensor") == 0) {
                // Simulate temperature check
                int temperature = rand() % 100;
                printf("Current Temperature: %d °F\n", temperature);
                if (temperature > 75) {
                    printf("Alert: Temperature is too high! Activating AC...\n");
                    smartHome[i].status = 1; // Turn on AC
                } else {
                    printf("Temperature is within normal range.\n");
                }
            }
        }
        pthread_mutex_unlock(&lock);
        sleep(5); // Check every 5 seconds
    }
    return NULL;
}

void addDevice(const char* name) {
    pthread_mutex_lock(&lock);
    if (deviceCount < MAX_SENSORS) {
        strcpy(smartHome[deviceCount].name, name);
        smartHome[deviceCount].status = 0; // Initialize device as OFF
        deviceCount++;
        printf("Device %s added.\n", name);
    } else {
        printf("Cannot add more devices. Maximum limit reached.\n");
    }
    pthread_mutex_unlock(&lock);
}

void toggleDevice(const char* name) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(smartHome[i].name, name) == 0) {
            smartHome[i].status = !smartHome[i].status; // Toggle status
            printf("Device %s is now %s.\n", name, smartHome[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found.\n", name);
    pthread_mutex_unlock(&lock);
}

void printDeviceStatus() {
    pthread_mutex_lock(&lock);
    printf("\nCurrent Device Status:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("%s: %s\n", smartHome[i].name, smartHome[i].status ? "ON" : "OFF");
    }
    printf("\n");
    pthread_mutex_unlock(&lock);
}

int main() {
    pthread_t sensorThread;
    pthread_mutex_init(&lock, NULL);
    srand(time(0));

    addDevice("Light");
    addDevice("Thermostat");
    addDevice("MotionSensor");
    addDevice("TemperatureSensor");
    addDevice("SecurityCamera");

    pthread_create(&sensorThread, NULL, monitorSensors, NULL);

    char command[BUFFER_SIZE];
    while (1) {
        printf("Enter command (toggle [device_name]/status/exit): ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strncmp(command, "toggle", 6) == 0) {
            char deviceName[30];
            sscanf(command + 7, "%s", deviceName);
            toggleDevice(deviceName);
        } else if (strcmp(command, "status") == 0) {
            printDeviceStatus();
        } else {
            printf("Unknown command.\n");
        }
    }

    pthread_cancel(sensorThread);
    pthread_join(sensorThread, NULL);
    pthread_mutex_destroy(&lock);

    return 0;
}