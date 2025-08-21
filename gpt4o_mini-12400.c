//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 50

typedef enum {
    LIGHT,
    THERMOSTAT,
    SECURITY_CAMERA,
    DEVICE_TYPE_COUNT  // To keep track of the number of device types
} DeviceType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    DeviceType type;
    int status;  // 0 for OFF, 1 for ON
    int value;   // For thermostat temperature setting
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char* name, DeviceType type) {
    if (deviceCount >= MAX_DEVICES) {
        printf("Device limit reached. Cannot add more devices.\n");
        return;
    }
    SmartDevice newDevice;
    strncpy(newDevice.name, name, MAX_NAME_LENGTH);
    newDevice.type = type;
    newDevice.status = 0;  // Default status is OFF
    newDevice.value = 0;   // Default value for thermostat
    devices[deviceCount++] = newDevice;
    printf("Device %s added successfully.\n", name);
}

void turnOnDevice(int index) {
    if (index >= 0 && index < deviceCount) {
        devices[index].status = 1;
        printf("%s has been turned ON.\n", devices[index].name);
    } else {
        printf("Invalid device index!\n");
    }
}

void turnOffDevice(int index) {
    if (index >= 0 && index < deviceCount) {
        devices[index].status = 0;
        printf("%s has been turned OFF.\n", devices[index].name);
    } else {
        printf("Invalid device index!\n");
    }
}

void setThermostat(int index, int temperature) {
    if (index >= 0 && index < deviceCount && devices[index].type == THERMOSTAT) {
        devices[index].value = temperature;
        printf("Thermostat %s set to %d degrees.\n", devices[index].name, temperature);
    } else {
        printf("Invalid thermostat index!\n");
    }
}

void displayDevices() {
    printf("\nSmart Home Device Status:\n");
    for (int i = 0; i < deviceCount; i++) {
        SmartDevice device = devices[i];
        printf("Device %d: %s | Type: %d | Status: %s | Value: %d\n", 
               i, device.name, device.type, 
               device.status ? "ON" : "OFF", device.value);
    }
}

int main() {
    addDevice("Living Room Light", LIGHT);
    addDevice("Bedroom Light", LIGHT);
    addDevice("Main Thermostat", THERMOSTAT);
    addDevice("Front Door Camera", SECURITY_CAMERA);

    displayDevices();

    turnOnDevice(0);  // Turn on Living Room Light
    setThermostat(2, 22);  // Set Main Thermostat to 22 degrees
    turnOnDevice(3);  // Turn on Front Door Camera

    displayDevices();

    turnOffDevice(1);  // Turn off Bedroom Light
    setThermostat(2, 20);  // Set Main Thermostat to 20 degrees
    turnOffDevice(3);  // Turn off Front Door Camera

    displayDevices();

    return 0;
}