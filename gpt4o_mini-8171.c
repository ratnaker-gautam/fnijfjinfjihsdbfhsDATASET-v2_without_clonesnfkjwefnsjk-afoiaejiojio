//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 50
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int id;
} Device;

typedef struct {
    int connections[MAX_DEVICES][MAX_DEVICES];
    int deviceCount;
    Device devices[MAX_DEVICES];
} NetworkTopology;

void initializeNetwork(NetworkTopology *network) {
    network->deviceCount = 0;
    for (int i = 0; i < MAX_DEVICES; i++) {
        for (int j = 0; j < MAX_DEVICES; j++) {
            network->connections[i][j] = 0;
        }
    }
}

void addDevice(NetworkTopology *network, const char *name) {
    if (network->deviceCount >= MAX_DEVICES) {
        printf("Maximum device limit reached!\n");
        return;
    }
    strncpy(network->devices[network->deviceCount].name, name, NAME_LENGTH);
    network->devices[network->deviceCount].id = network->deviceCount;
    network->deviceCount++;
}

void connectDevices(NetworkTopology *network, int device1ID, int device2ID) {
    if (device1ID < 0 || device1ID >= network->deviceCount || 
        device2ID < 0 || device2ID >= network->deviceCount) {
        printf("Invalid device ID(s) for connection.\n");
        return;
    }
    network->connections[device1ID][device2ID] = 1;
    network->connections[device2ID][device1ID] = 1; // undirected connection
}

void displayNetwork(const NetworkTopology *network) {
    printf("Network Topology:\n");
    for (int i = 0; i < network->deviceCount; i++) {
        printf("Device ID: %d, Name: %s\n", network->devices[i].id, network->devices[i].name);
    }
    
    printf("\nConnections:\n");
    for (int i = 0; i < network->deviceCount; i++) {
        for (int j = 0; j < network->deviceCount; j++) {
            if (network->connections[i][j]) {
                printf("%s <--> %s\n", network->devices[i].name, network->devices[j].name);
            }
        }
    }
}

void freeNetwork(NetworkTopology *network) {
    // Currently nothing to free as we are using stack allocated arrays
    // Placeholder for dynamic memory in extended functionality
}

int main() {
    NetworkTopology network;
    initializeNetwork(&network);
    
    addDevice(&network, "Router");
    addDevice(&network, "PC1");
    addDevice(&network, "PC2");
    addDevice(&network, "Server");
    
    connectDevices(&network, 0, 1); // Router to PC1
    connectDevices(&network, 0, 2); // Router to PC2
    connectDevices(&network, 1, 3); // PC1 to Server
    connectDevices(&network, 2, 3); // PC2 to Server
    
    displayNetwork(&network);
    
    freeNetwork(&network);
    
    return 0;
}