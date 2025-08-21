//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define NAME_LENGTH 50

typedef struct Device {
    char name[NAME_LENGTH];
    struct Device *connections[MAX_DEVICES];
    int connectionCount;
} Device;

void initializeDevice(Device *device, const char *name) {
    strncpy(device->name, name, NAME_LENGTH);
    device->connectionCount = 0;
}

void addConnection(Device *device1, Device *device2) {
    if (device1->connectionCount < MAX_DEVICES && device2->connectionCount < MAX_DEVICES) {
        device1->connections[device1->connectionCount] = device2;
        device2->connections[device2->connectionCount] = device1; // bidirectional
        device1->connectionCount++;
        device2->connectionCount++;
    } else {
        printf("Maximum device connections reached.\n");
    }
}

void displayTopology(Device devices[], int deviceCount) {
    printf("\nNetwork Topology:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("%s is connected to: ", devices[i].name);
        for (int j = 0; j < devices[i].connectionCount; j++) {
            printf("%s ", devices[i].connections[j]->name);
        }
        printf("\n");
    }
}

int main() {
    Device devices[MAX_DEVICES];
    int deviceCount = 0;

    // Initializing devices
    initializeDevice(&devices[deviceCount++], "Router");
    initializeDevice(&devices[deviceCount++], "Switch1");
    initializeDevice(&devices[deviceCount++], "Switch2");
    initializeDevice(&devices[deviceCount++], "Server1");
    initializeDevice(&devices[deviceCount++], "Server2");
    initializeDevice(&devices[deviceCount++], "Client1");
    initializeDevice(&devices[deviceCount++], "Client2");

    // Creating connections
    addConnection(&devices[0], &devices[1]); // Router <-> Switch1
    addConnection(&devices[0], &devices[2]); // Router <-> Switch2
    addConnection(&devices[1], &devices[3]); // Switch1 <-> Server1
    addConnection(&devices[1], &devices[4]); // Switch1 <-> Server2
    addConnection(&devices[2], &devices[5]); // Switch2 <-> Client1
    addConnection(&devices[2], &devices[6]); // Switch2 <-> Client2

    // Display the network topology
    displayTopology(devices, deviceCount);

    // Ending the program gracefully
    printf("\nNetwork mapping completed. Exiting...\n");
    return 0;
}