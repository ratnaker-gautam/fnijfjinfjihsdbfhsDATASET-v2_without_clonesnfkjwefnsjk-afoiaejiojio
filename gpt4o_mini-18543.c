//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10

typedef struct {
    char name[20];
    int status; // 0: off, 1: on
} Device;

typedef struct {
    char name[20];
    int temperature; // in Celsius
} Thermostat;

typedef struct {
    Device lights[MAX_DEVICES];
    Thermostat thermostat;
    int security_status; // 0: disengaged, 1: engaged
    int num_devices;
} SmartHome;

void initializeHome(SmartHome* home) {
    home->num_devices = 0;
    home->security_status = 0;
    strcpy(home->thermostat.name, "Main Thermostat");
    home->thermostat.temperature = 22; // Default temperature
}

void addDevice(SmartHome* home, const char* device_name) {
    if (home->num_devices < MAX_DEVICES) {
        strcpy(home->lights[home->num_devices].name, device_name);
        home->lights[home->num_devices].status = 0; // Initially off
        home->num_devices++;
        printf("Device %s added to the smart home.\n", device_name);
    } else {
        printf("Cannot add more devices. Maximum limit reached.\n");
    }
}

void toggleDevice(SmartHome* home, const char* device_name) {
    for (int i = 0; i < home->num_devices; i++) {
        if (strcmp(home->lights[i].name, device_name) == 0) {
            home->lights[i].status = !home->lights[i].status; // Toggle status
            printf("The device %s is now %s.\n", device_name, home->lights[i].status ? "on" : "off");
            return;
        }
    }
    printf("Device %s not found.\n", device_name);
}

void setThermostat(SmartHome* home, int temperature) {
    home->thermostat.temperature = temperature;
    printf("Thermostat set to %d degrees Celsius.\n", temperature);
}

void engageSecurity(SmartHome* home) {
    home->security_status = 1;
    printf("Security system engaged.\n");
}

void disengageSecurity(SmartHome* home) {
    home->security_status = 0;
    printf("Security system disengaged.\n");
}

void displayHomeStatus(const SmartHome* home) {
    printf("\n--- Smart Home Status ---\n");
    printf("Thermostat: %s, Set to %d°C\n", home->thermostat.name, home->thermostat.temperature);
    printf("Security Status: %s\n", home->security_status ? "Engaged" : "Disengaged");
    printf("Devices:\n");
    for (int i = 0; i < home->num_devices; i++) {
        printf(" - %s: %s\n", home->lights[i].name, home->lights[i].status ? "On" : "Off");
    }
    printf("------------------------\n");
}

int main() {
    SmartHome home;
    initializeHome(&home);

    addDevice(&home, "Living Room Light");
    addDevice(&home, "Kitchen Light");
    addDevice(&home, "Bedroom Light");

    displayHomeStatus(&home);
    
    toggleDevice(&home, "Living Room Light");
    setThermostat(&home, 21);
    engageSecurity(&home);
    
    displayHomeStatus(&home);

    toggleDevice(&home, "Bedroom Light");
    disengageSecurity(&home);

    displayHomeStatus(&home);

    return 0;
}