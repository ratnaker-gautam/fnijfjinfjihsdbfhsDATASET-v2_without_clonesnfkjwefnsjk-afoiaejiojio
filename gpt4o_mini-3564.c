//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define INTERCONNECTION_DISTANCE 100
#define DEVICE_NAME_LENGTH 20

typedef struct Device {
    char name[DEVICE_NAME_LENGTH];
    int id;
    struct Device* connections[MAX_DEVICES];
    int connection_count;
} Device;

// Function prototypes
void createDevice(Device* device, const char* name, int id);
void connectDevices(Device* dev1, Device* dev2);
void showConnections(Device* device);
void printTopology(Device devices[], int count);
void introduceDevice(Device* device);

int main() {
    Device devices[MAX_DEVICES];
    int deviceCount = 0;

    printf("Welcome to The Great Network Adventure!\n");
    printf("Let's start mapping out devices in this chaotic network...\n");

    // Creating devices
    createDevice(&devices[deviceCount++], "Router", 1);
    createDevice(&devices[deviceCount++], "Switchy McSwitchface", 2);
    createDevice(&devices[deviceCount++], "The Great Firewall", 3);
    createDevice(&devices[deviceCount++], "Mad Printer", 4);
    
    // Connecting devices
    connectDevices(&devices[0], &devices[1]); // Router <-> Switch
    connectDevices(&devices[1], &devices[2]); // Switch <-> Firewall
    connectDevices(&devices[2], &devices[3]); // Firewall <-> Printer

    // Introduce each device
    for (int i = 0; i < deviceCount; i++) {
        introduceDevice(&devices[i]);
    }

    // Show connections
    printTopology(devices, deviceCount);

    printf("Congratulations! You've successfully mapped the network!\n");
    printf("Just remember to keep the cables untangled — it could get messy!\n");

    return 0;
}

void createDevice(Device* device, const char* name, int id) {
    strncpy(device->name, name, DEVICE_NAME_LENGTH);
    device->id = id;
    device->connection_count = 0;
    printf("Created device: %s (ID: %d)\n", device->name, device->id);
}

void connectDevices(Device* dev1, Device* dev2) {
    if (dev1->connection_count < MAX_DEVICES && dev2->connection_count < MAX_DEVICES) {
        dev1->connections[dev1->connection_count++] = dev2;
        dev2->connections[dev2->connection_count++] = dev1; // Bi-directional connection
        printf("Connected %s to %s (because why not?)\n", dev1->name, dev2->name);
    } else {
        printf("Connection limit reached! Can't connect %s and %s.\n", dev1->name, dev2->name);
    }
}

void introduceDevice(Device* device) {
    printf("Hi, I'm %s! I'm the coolest device around. (ID: %d)\n", device->name, device->id);
}

void printTopology(Device devices[], int count) {
    printf("\nNetwork Topology:\n");
    for (int i = 0; i < count; i++) {
        printf("%s's connections:\n", devices[i].name);
        for (int j = 0; j < devices[i].connection_count; j++) {
            printf(" - %s\n", devices[i].connections[j]->name);
        }
    }
}