//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 50
#define MAX_NAME_LENGTH 30
#define MAX_CONNECTIONS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int connections[MAX_CONNECTIONS];
    int connectionCount;
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int deviceCount;
} Network;

void initializeNetwork(Network *network) {
    network->deviceCount = 0;
}

void addDevice(Network *network, const char *name) {
    if (network->deviceCount < MAX_DEVICES) {
        strncpy(network->devices[network->deviceCount].name, name, MAX_NAME_LENGTH);
        network->devices[network->deviceCount].connectionCount = 0;
        network->deviceCount++;
        printf("Device '%s' added to the network.\n", name);
    } else {
        printf("Network is full! Cannot add device '%s'.\n", name);
    }
}

void connectDevices(Network *network, int deviceIndex1, int deviceIndex2) {
    if (deviceIndex1 < network->deviceCount && deviceIndex2 < network->deviceCount) {
        if (network->devices[deviceIndex1].connectionCount < MAX_CONNECTIONS && 
            network->devices[deviceIndex2].connectionCount < MAX_CONNECTIONS) {
            
            network->devices[deviceIndex1].connections[network->devices[deviceIndex1].connectionCount++] = deviceIndex2;
            network->devices[deviceIndex2].connections[network->devices[deviceIndex2].connectionCount++] = deviceIndex1;
            printf("Connected '%s' and '%s'.\n", network->devices[deviceIndex1].name, network->devices[deviceIndex2].name);
        } else {
            printf("Cannot connect devices: one or both devices have reached max connections.\n");
        }
    } else {
        printf("Invalid device indices for connection.\n");
    }
}

void displayNetwork(Network *network) {
    printf("\nNetwork Topology:\n");
    for (int i = 0; i < network->deviceCount; i++) {
        printf("[Device %d: %s] --> Connections: ", i, network->devices[i].name);
        for (int j = 0; j < network->devices[i].connectionCount; j++) {
            printf("%s ", network->devices[network->devices[i].connections[j]].name);
        }
        printf("\n");
    }
}

int main() {
    Network myNetwork;
    initializeNetwork(&myNetwork);

    // Adding Devices
    addDevice(&myNetwork, "Router 1");
    addDevice(&myNetwork, "Switch 1");
    addDevice(&myNetwork, "PC 1");
    addDevice(&myNetwork, "PC 2");
    addDevice(&myNetwork, "Server 1");

    // Connecting Devices
    connectDevices(&myNetwork, 0, 1); // Router 1 <-> Switch 1
    connectDevices(&myNetwork, 1, 2); // Switch 1 <-> PC 1
    connectDevices(&myNetwork, 1, 3); // Switch 1 <-> PC 2
    connectDevices(&myNetwork, 1, 4); // Switch 1 <-> Server 1

    // Display Network
    displayNetwork(&myNetwork);

    return 0;
}