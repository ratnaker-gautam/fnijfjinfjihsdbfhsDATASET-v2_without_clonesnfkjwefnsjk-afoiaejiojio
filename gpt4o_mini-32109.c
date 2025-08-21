//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 10
#define DEVICE_NAME_LENGTH 30

typedef enum {
    ON,
    OFF
} DeviceState;

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    DeviceState state;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char* name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, DEVICE_NAME_LENGTH);
        devices[deviceCount].state = OFF; // All devices start off
        deviceCount++;
        printf("Device '%s' added successfully.\n", name);
    } else {
        printf("Device limit reached. Cannot add more devices.\n");
    }
}

void toggleDevice(const char* name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = (devices[i].state == ON) ? OFF : ON;
            const char *stateStr = (devices[i].state == ON) ? "ON" : "OFF";
            printf("Device '%s' is now %s.\n", name, stateStr);
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void displayDevices() {
    printf("\n----- Smart Home Devices -----\n");
    for (int i = 0; i < deviceCount; i++) {
        const char *stateStr = (devices[i].state == ON) ? "ON" : "OFF";
        printf("%d. %s is currently %s\n", i + 1, devices[i].name, stateStr);
    }
    printf("-------------------------------\n");
}

void simulateSchedule() {
    printf("\n--- Device Scheduling Simulation ---\n");
    while(1) {
        time_t now;
        time(&now);
        struct tm *local = localtime(&now);
        int hour = local->tm_hour;

        if (hour == 7) { // Turn on devices at 7 AM
            for (int i = 0; i < deviceCount; i++) {
                devices[i].state = ON;
            }
            printf("All devices turned ON at 7 AM.\n");
        } else if (hour == 23) { // Turn off devices at 11 PM
            for (int i = 0; i < deviceCount; i++) {
                devices[i].state = OFF;
            }
            printf("All devices turned OFF at 11 PM.\n");
        }

        sleep(3600); // Wait for an hour
    }
}

int main() {
    int choice;
    char deviceName[DEVICE_NAME_LENGTH];

    addDevice("Living Room Light");
    addDevice("Thermostat");
    addDevice("Security Camera");
    addDevice("Smart TV");

    while (1) {
        printf("\nSmart Home Automation System\n");
        printf("1. Add Device\n");
        printf("2. Toggle Device\n");
        printf("3. Display Devices\n");
        printf("4. Start Device Scheduling Simulation\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To clear the newline character from input buffer

        switch (choice) {
            case 1:
                printf("Enter device name to add: ");
                fgets(deviceName, DEVICE_NAME_LENGTH, stdin);
                deviceName[strcspn(deviceName, "\n")] = '\0'; // Remove newline
                addDevice(deviceName);
                break;
            case 2:
                printf("Enter device name to toggle: ");
                fgets(deviceName, DEVICE_NAME_LENGTH, stdin);
                deviceName[strcspn(deviceName, "\n")] = '\0'; // Remove newline
                toggleDevice(deviceName);
                break;
            case 3:
                displayDevices();
                break;
            case 4:
                // Run the simulateSchedule function in a separate process to allow user interaction
                if (fork() == 0) {
                    simulateSchedule();
                    exit(0); // Exit child process
                } else {
                    printf("Scheduling simulation started in background...\n");
                }
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }

    return 0;
}