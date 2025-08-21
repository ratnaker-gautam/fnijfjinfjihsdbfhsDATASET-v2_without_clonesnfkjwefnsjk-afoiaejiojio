//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define MAX_NAME_LENGTH 50

typedef enum { COMPUTER, ROUTER } DeviceType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    DeviceType type;
    int connectedDevices[MAX_DEVICES];
    int totalConnections;
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int totalDevices;
} Network;

void initializeNetwork(Network *network) {
    network->totalDevices = 0;
}

int addDevice(Network *network, char *name, DeviceType type) {
    if (network->totalDevices >= MAX_DEVICES) {
        printf("Cannot add more devices. Maximum limit reached.\n");
        return -1;
    }
    strcpy(network->devices[network->totalDevices].name, name);
    network->devices[network->totalDevices].type = type;
    network->devices[network->totalDevices].totalConnections = 0;
    network->totalDevices++;
    return network->totalDevices - 1;
}

void connectDevices(Network *network, int deviceIndex1, int deviceIndex2) {
    if (deviceIndex1 < 0 || deviceIndex1 >= network->totalDevices || 
        deviceIndex2 < 0 || deviceIndex2 >= network->totalDevices) {
        printf("Invalid device index!\n");
        return;
    }
    if (network->devices[deviceIndex1].totalConnections >= MAX_DEVICES) {
        printf("%s cannot connect to more devices.\n", network->devices[deviceIndex1].name);
        return;
    }
    network->devices[deviceIndex1].connectedDevices[network->devices[deviceIndex1].totalConnections++] = deviceIndex2;
    network->devices[deviceIndex2].connectedDevices[network->devices[deviceIndex2].totalConnections++] = deviceIndex1; 
}

void displayNetworkTopology(const Network *network) {
    printf("Network Topology:\n");
    for (int i = 0; i < network->totalDevices; i++) {
        printf("Device: %s (%s)\n", 
            network->devices[i].name, 
            network->devices[i].type == COMPUTER ? "Computer" : "Router");
        printf("Connected to: ");
        for (int j = 0; j < network->devices[i].totalConnections; j++) {
            printf("%s ", network->devices[network->devices[i].connectedDevices[j]].name);
        }
        printf("\n");
    }
}

int main() {
    Network network;
    initializeNetwork(&network);

    int computer1 = addDevice(&network, "Computer1", COMPUTER);
    int computer2 = addDevice(&network, "Computer2", COMPUTER);
    int router1 = addDevice(&network, "Router1", ROUTER);
    int computer3 = addDevice(&network, "Computer3", COMPUTER);

    connectDevices(&network, computer1, router1);
    connectDevices(&network, computer2, router1);
    connectDevices(&network, computer3, computer1);

    displayNetworkTopology(&network);

    return 0;
}