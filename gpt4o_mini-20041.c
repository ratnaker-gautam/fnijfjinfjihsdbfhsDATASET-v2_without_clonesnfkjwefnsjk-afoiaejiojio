//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 20
#define MAX_NAME_LENGTH 30

// Device status enumeration
typedef enum {
    OFF,
    ON
} DeviceStatus;

// Structure for all smart home devices
typedef struct {
    char name[MAX_NAME_LENGTH];
    DeviceStatus status;
    int brightness; // for lights, 0-100%
    int temperature; // for thermostats
} SmartDevice;

// Function prototypes
void initializeDevices(SmartDevice devices[], int count);
void printDeviceStatus(SmartDevice devices[], int count);
void toggleDevice(SmartDevice *device);
void setBrightness(SmartDevice *device, int brightness);
void setTemperature(SmartDevice *device, int temperature);
void simulateTimeBasedRules(SmartDevice devices[], int count);

int main() {
    SmartDevice devices[MAX_DEVICES];
    int deviceCount = 5; // number of devices

    // Initialize devices
    initializeDevices(devices, deviceCount);

    // Main control loop
    while (1) {
        printDeviceStatus(devices, deviceCount);
        simulateTimeBasedRules(devices, deviceCount);

        // Simulate a user input or command (could expand for real input)
        int action = rand() % 5;
        if (action < deviceCount) {
            toggleDevice(&devices[action]);  // Toggle random device
        }

        // Simulate changing brightness or temperature for demonstration
        if (rand() % 2 == 0) {
            setBrightness(&devices[rand() % deviceCount], rand() % 101);
        } else {
            setTemperature(&devices[rand() % deviceCount], rand() % 31 + 15); // 15-45°C
        }

        sleep(5); // wait for 5 seconds before next iteration
    }

    return 0;
}

// Function to initialize smart home devices
void initializeDevices(SmartDevice devices[], int count) {
    strcpy(devices[0].name, "Living Room Light");
    devices[0].status = OFF;
    devices[0].brightness = 0;

    strcpy(devices[1].name, "Kitchen Light");
    devices[1].status = OFF;
    devices[1].brightness = 0;

    strcpy(devices[2].name, "Bedroom Thermostat");
    devices[2].status = OFF;
    devices[2].temperature = 22;

    strcpy(devices[3].name, "Hallway Light");
    devices[3].status = OFF;
    devices[3].brightness = 0;

    strcpy(devices[4].name, "Bathroom Thermostat");
    devices[4].status = OFF;
    devices[4].temperature = 22;
}

// Function to print the status of all devices
void printDeviceStatus(SmartDevice devices[], int count) {
    printf("\nCurrent Smart Home Device Status:\n");
    for (int i = 0; i < count; i++) {
        printf("Device: %s, Status: %s", devices[i].name, devices[i].status == ON ? "ON" : "OFF");
        if (strcmp(devices[i].name, "Thermostat") == 0) {
            printf(", Temperature: %d°C", devices[i].temperature);
        } else {
            printf(", Brightness: %d%%", devices[i].brightness);
        }
        printf("\n");
    }
}

// Function to toggle the status of a device
void toggleDevice(SmartDevice *device) {
    device->status = (device->status == ON) ? OFF : ON;
    printf("Toggled Device: %s to %s\n", device->name, device->status == ON ? "ON" : "OFF");
}

// Function to set brightness of a light
void setBrightness(SmartDevice *device, int brightness) {
    if (brightness < 0 || brightness > 100) {
        printf("Invalid brightness value. Must be between 0-100.\n");
        return;
    }
    device->brightness = brightness;
    printf("Set %s brightness to %d%%\n", device->name, brightness);
}

// Function to set temperature of a thermostat
void setTemperature(SmartDevice *device, int temperature) {
    if (temperature < 15 || temperature > 45) {
        printf("Invalid temperature value. Must be between 15-45°C.\n");
        return;
    }
    device->temperature = temperature;
    printf("Set %s temperature to %d°C\n", device->name, temperature);
}

// Function to simulate time-based rules for devices
void simulateTimeBasedRules(SmartDevice devices[], int count) {
    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);

    // Example: Turn on the living room light if it's evening (after 6 PM)
    if (tm_now->tm_hour >= 18 && devices[0].status == OFF) {
        toggleDevice(&devices[0]);
        setBrightness(&devices[0], 75); // Evening light is bright
    }

    // Example: Turn off the kitchen light if it's night (after 10 PM)
    if (tm_now->tm_hour >= 22 && devices[1].status == ON) {
        toggleDevice(&devices[1]);
    }
}