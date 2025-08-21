//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define INF 9999

typedef struct {
    char name[20];
    int x;
    int y;
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int adjacencyMatrix[MAX_DEVICES][MAX_DEVICES];
    int deviceCount;
} Network;

void initializeNetwork(Network* network) {
    network->deviceCount = 0;
    for (int i = 0; i < MAX_DEVICES; i++) {
        for (int j = 0; j < MAX_DEVICES; j++) {
            network->adjacencyMatrix[i][j] = (i == j) ? 0 : INF;
        }
    }
}

void addDevice(Network* network, const char* name, int x, int y) {
    if (network->deviceCount < MAX_DEVICES) {
        strcpy(network->devices[network->deviceCount].name, name);
        network->devices[network->deviceCount].x = x;
        network->devices[network->deviceCount].y = y;
        network->deviceCount++;
    } else {
        printf("Network is full! Cannot add more devices.\n");
    }
}

void connectDevices(Network* network, int srcIndex, int destIndex, int cost) {
    if (srcIndex < network->deviceCount && destIndex < network->deviceCount) {
        network->adjacencyMatrix[srcIndex][destIndex] = cost;
        network->adjacencyMatrix[destIndex][srcIndex] = cost;
    } else {
        printf("Invalid device indices for connection!\n");
    }
}

void displayTopology(Network* network) {
    printf("Network Topology:\n");
    for (int i = 0; i < network->deviceCount; i++) {
        printf("%s at (%d, %d)\n", network->devices[i].name, network->devices[i].x, network->devices[i].y);
    }
    
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < network->deviceCount; i++) {
        for (int j = 0; j < network->deviceCount; j++) {
            if (network->adjacencyMatrix[i][j] == INF) {
                printf("INF ");
            } else {
                printf("%d ", network->adjacencyMatrix[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    Network myNetwork;
    initializeNetwork(&myNetwork);
    
    addDevice(&myNetwork, "Router", 0, 0);
    addDevice(&myNetwork, "Switch", 1, 2);
    addDevice(&myNetwork, "PC_A", 2, 1);
    addDevice(&myNetwork, "PC_B", 3, 3);
    addDevice(&myNetwork, "Server", 4, 0);
    
    connectDevices(&myNetwork, 0, 1, 1); // Router to Switch
    connectDevices(&myNetwork, 1, 2, 2); // Switch to PC_A
    connectDevices(&myNetwork, 1, 3, 1); // Switch to PC_B
    connectDevices(&myNetwork, 0, 4, 3); // Router to Server

    displayTopology(&myNetwork);
    
    return 0;
}