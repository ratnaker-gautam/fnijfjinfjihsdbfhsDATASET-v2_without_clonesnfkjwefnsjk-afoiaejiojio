//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define MAX_NAME_LENGTH 50

typedef struct Device {
    char name[MAX_NAME_LENGTH];
    int connections[MAX_DEVICES];
    int connectionCount;
} Device;

typedef struct Network {
    Device devices[MAX_DEVICES];
    int deviceCount;
} Network;

void initNetwork(Network *network) {
    network->deviceCount = 0;
}

void addDevice(Network *network, const char *name) {
    if (network->deviceCount < MAX_DEVICES) {
        strcpy(network->devices[network->deviceCount].name, name);
        network->devices[network->deviceCount].connectionCount = 0;
        network->deviceCount++;
    } else {
        printf("Network is full. Cannot add more devices.\n");
    }
}

void connectDevices(Network *network, const char *name1, const char *name2) {
    int deviceIndex1 = -1;
    int deviceIndex2 = -1;

    for (int i = 0; i < network->deviceCount; i++) {
        if (strcmp(network->devices[i].name, name1) == 0) {
            deviceIndex1 = i;
        }
        if (strcmp(network->devices[i].name, name2) == 0) {
            deviceIndex2 = i;
        }
    }

    if (deviceIndex1 != -1 && deviceIndex2 != -1) {
        network->devices[deviceIndex1].connections[network->devices[deviceIndex1].connectionCount++] = deviceIndex2;
        network->devices[deviceIndex2].connections[network->devices[deviceIndex2].connectionCount++] = deviceIndex1;
    } else {
        printf("Error: One or both devices not found.\n");
    }
}

void displayNetwork(const Network *network) {
    printf("Network Topology:\n");
    for (int i = 0; i < network->deviceCount; i++) {
        printf("Device: %s\n", network->devices[i].name);
        printf("Connections: ");
        for (int j = 0; j < network->devices[i].connectionCount; j++) {
            printf("%s ", network->devices[network->devices[i].connections[j]].name);
        }
        printf("\n");
    }
}

void freeNetwork(Network *network) {
    // In this case, nothing needs to be freed as we're not using dynamic memory
}

int main() {
    Network network;
    initNetwork(&network);

    addDevice(&network, "Router");
    addDevice(&network, "Switch1");
    addDevice(&network, "Server1");
    addDevice(&network, "PC1");
    addDevice(&network, "PC2");

    connectDevices(&network, "Router", "Switch1");
    connectDevices(&network, "Switch1", "Server1");
    connectDevices(&network, "Switch1", "PC1");
    connectDevices(&network, "Switch1", "PC2");

    displayNetwork(&network);
    freeNetwork(&network);

    return 0;
}