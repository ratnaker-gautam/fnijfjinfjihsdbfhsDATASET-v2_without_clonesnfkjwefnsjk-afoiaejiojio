//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 20

typedef struct Device {
    char name[MAX_NAME_LENGTH];
    int connections[MAX_DEVICES];
    int connection_count;
} Device;

typedef struct Topology {
    Device devices[MAX_DEVICES];
    int device_count;
} Topology;

void add_device(Topology *topology, const char *name) {
    if (topology->device_count >= MAX_DEVICES) {
        printf("Cannot add more devices, the limit is reached!\n");
        return;
    }
    strncpy(topology->devices[topology->device_count].name, name, MAX_NAME_LENGTH);
    topology->devices[topology->device_count].connection_count = 0;
    topology->device_count++;
}

void connect_devices(Topology *topology, const char *name1, const char *name2) {
    int index1 = -1, index2 = -1;

    for (int i = 0; i < topology->device_count; ++i) {
        if (strcmp(topology->devices[i].name, name1) == 0) {
            index1 = i;
        }
        if (strcmp(topology->devices[i].name, name2) == 0) {
            index2 = i;
        }
    }

    if (index1 == -1 || index2 == -1) {
        printf("One of the devices does not exist!\n");
        return;
    }

    // Connect device 1 to device 2
    topology->devices[index1].connections[topology->devices[index1].connection_count++] = index2;
    // Connect device 2 to device 1
    topology->devices[index2].connections[topology->devices[index2].connection_count++] = index1;
}

void print_topology(const Topology *topology) {
    printf("\nSurprise! Here’s the network topology:\n");
    for (int i = 0; i < topology->device_count; ++i) {
        printf("Device: %s\n", topology->devices[i].name);
        printf("Connected to: ");
        for (int j = 0; j < topology->devices[i].connection_count; ++j) {
            printf("%s ", topology->devices[topology->devices[i].connections[j]].name);
        }
        printf("\n\n");
    }
}

int main() {
    Topology network;
    network.device_count = 0;

    // Adding devices
    add_device(&network, "Router");
    add_device(&network, "Switch");
    add_device(&network, "PC1");
    add_device(&network, "PC2");
    add_device(&network, "Printer");

    // Connecting devices
    connect_devices(&network, "Router", "Switch");
    connect_devices(&network, "Switch", "PC1");
    connect_devices(&network, "Switch", "PC2");
    connect_devices(&network, "PC1", "Printer");

    // Print the network topology
    print_topology(&network);
    
    // Fun surprise!
    printf("🎉🎈 Surprise! The network is fully mapped! 🎈🎉\n");

    return 0;
}