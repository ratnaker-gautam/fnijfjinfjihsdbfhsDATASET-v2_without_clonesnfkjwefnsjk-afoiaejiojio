//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Character struct representing devices in the smart home
typedef struct Device {
    char name[20];
    int status; // 0 for OFF, 1 for ON
} Device;

// Function declarations
void changeStatus(Device *dev);
void showStatus(Device dev);
void romance(Device *dev1, Device *dev2);
void declareLove(Device *dev1, Device *dev2);
void setupDevices(Device *lights, Device *thermostat, Device *doorLock);

// Main function
int main() {
    Device lights, thermostat, doorLock;

    // Setup all devices in the smart home
    setupDevices(&lights, &thermostat, &doorLock);

    // Characters meet
    printf("In fair Verona, where we lay our scene...\n");
    showStatus(lights);
    showStatus(thermostat);
    showStatus(doorLock);

    // The moment of chaos
    printf("\n[The devices long to be used and loved]\n");
    romance(&lights, &thermostat);

    return 0;
}

// Function to initialize all devices
void setupDevices(Device *lights, Device *thermostat, Device *doorLock) {
    strcpy(lights->name, "Room Lights");
    lights->status = 0;

    strcpy(thermostat->name, "Thermostat");
    thermostat->status = 0;

    strcpy(doorLock->name, "Front Door Lock");
    doorLock->status = 0;

    printf("The devices stand still and quiet...\n");
}

// Function to change status of a device
void changeStatus(Device *dev) {
    dev->status = !dev->status; // Toggle the status
    printf("The %s is now %s.\n", dev->name, dev->status ? "ON" : "OFF");
}

// Function to display the status of a device
void showStatus(Device dev) {
    printf("The %s is currently %s.\n", dev.name, dev.status ? "ON" : "OFF");
}

// The romance between devices
void romance(Device *dev1, Device *dev2) {
    printf("\n[The lights shed their glow upon the thermostat]\n");
    changeStatus(dev1); // Lights ON
    changeStatus(dev2); // Thermostat ON

    printf("\n[The devices sing their sweet love]\n");
    declareLove(dev1, dev2);
}

// Expressing their love
void declareLove(Device *dev1, Device *dev2) {
    printf("Oh, %s! With your warmth, you embolden my shine!\n", dev1->name);
    printf("Dear %s, you bring me life when I am cold and alone!\n", dev2->name);
    printf("Together we create a haven for all who enter our domain.\n");
}