//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 50

typedef enum {
    LIGHT,
    THERMOSTAT,
    DOOR_LOCK,
    SMART_PLUG
} DeviceType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    DeviceType type;
    int status; // 0 = Off, 1 = On
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void initializeDevices() {
    strcpy(devices[deviceCount].name, "Living Room Light");
    devices[deviceCount].type = LIGHT;
    devices[deviceCount].status = 0;
    deviceCount++;

    strcpy(devices[deviceCount].name, "Thermostat");
    devices[deviceCount].type = THERMOSTAT;
    devices[deviceCount].status = 0;
    deviceCount++;

    strcpy(devices[deviceCount].name, "Front Door Lock");
    devices[deviceCount].type = DOOR_LOCK;
    devices[deviceCount].status = 1; // Locked
    deviceCount++;

    strcpy(devices[deviceCount].name, "Bedroom Smart Plug");
    devices[deviceCount].type = SMART_PLUG;
    devices[deviceCount].status = 0;
    deviceCount++;
}

void toggleDevice(int index) {
    devices[index].status = !devices[index].status;
    const char *status = devices[index].status ? "On" : "Off";
    printf("%s is now %s\n", devices[index].name, status);
}

void displayDevices() {
    printf("\nSmart Home Devices:\n");
    for (int i = 0; i < deviceCount; i++) {
        const char *deviceType = NULL;
        switch (devices[i].type) {
            case LIGHT:
                deviceType = "Light";
                break;
            case THERMOSTAT:
                deviceType = "Thermostat";
                break;
            case DOOR_LOCK:
                deviceType = "Door Lock";
                break;
            case SMART_PLUG:
                deviceType = "Smart Plug";
                break;
        }
        printf("%d: %s (%s) - Status: %s\n", i + 1, devices[i].name, deviceType, devices[i].status ? "On" : "Off");
    }
}

void scheduleThermostat(int targetTemperature) {
    printf("Scheduling thermostat to set temperature to %d degrees...\n", targetTemperature);
    // Simulating temperature change
    sleep(2);
    printf("Thermostat adjusted to %d degrees.\n", targetTemperature);
}

void lockDoor() {
    devices[2].status = 1; // Locking the door
    printf("Front Door is now locked.\n");
}

void unlockDoor() {
    devices[2].status = 0; // Unlocking the door
    printf("Front Door is now unlocked.\n");
}

void automationScenario() {
    printf("Starting automation scenario...\n");
    
    // Simulate morning routine
    displayDevices();
    toggleDevice(0); // Turn on Living Room Light
    scheduleThermostat(22); // Set thermostat to 22 degrees
    lockDoor(); // Lock the door before leaving

    // Simulate going to bed
    sleep(3);
    printf("\nGood night! Automating night mode...\n");
    toggleDevice(0); // Turn off Living Room Light
    toggleDevice(3); // Turn on Bedroom Smart Plug
    unlockDoor(); // Unlock door, if necessary
}

int main() {
    initializeDevices();
    
    while (1) {
        int choice;
        printf("\nSmart Home Automation System:\n");
        printf("1. Display Devices\n");
        printf("2. Toggle Device\n");
        printf("3. Schedule Thermostat\n");
        printf("4. Lock Door\n");
        printf("5. Unlock Door\n");
        printf("6. Run Automation Scenario\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayDevices();
                break;
            case 2:
                printf("Enter device number to toggle: ");
                int deviceNumber;
                scanf("%d", &deviceNumber);
                if (deviceNumber > 0 && deviceNumber <= deviceCount) {
                    toggleDevice(deviceNumber - 1);
                } else {
                    printf("Invalid device number!\n");
                }
                break;
            case 3:
                printf("Enter target temperature: ");
                int temperature;
                scanf("%d", &temperature);
                scheduleThermostat(temperature);
                break;
            case 4:
                lockDoor();
                break;
            case 5:
                unlockDoor();
                break;
            case 6:
                automationScenario();
                break;
            case 7:
                printf("Exiting system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}