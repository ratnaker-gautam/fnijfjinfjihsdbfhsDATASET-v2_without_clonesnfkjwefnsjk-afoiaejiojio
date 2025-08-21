//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define MAX_NAME_LENGTH 50

typedef struct Device {
    char name[MAX_NAME_LENGTH];
    char ipAddress[MAX_NAME_LENGTH];
    int connectedDevices[MAX_DEVICES];
    int connectedCount;
} Device;

typedef struct NetworkTopology {
    Device devices[MAX_DEVICES];
    int deviceCount;
} NetworkTopology;

void initializeNetworkTopology(NetworkTopology* network) {
    network->deviceCount = 0;
}

void addDevice(NetworkTopology* network, const char* name, const char* ipAddress) {
    if (network->deviceCount >= MAX_DEVICES) {
        printf("Error: Device limit reached.\n");
        return;
    }
    strcpy(network->devices[network->deviceCount].name, name);
    strcpy(network->devices[network->deviceCount].ipAddress, ipAddress);
    network->devices[network->deviceCount].connectedCount = 0;
    network->deviceCount++;
}

void connectDevices(NetworkTopology* network, const char* device1Name, const char* device2Name) {
    int device1Index = -1;
    int device2Index = -1;
    
    for (int i = 0; i < network->deviceCount; i++) {
        if (strcmp(network->devices[i].name, device1Name) == 0) {
            device1Index = i;
        }
        if (strcmp(network->devices[i].name, device2Name) == 0) {
            device2Index = i;
        }
    }
 
    if (device1Index == -1 || device2Index == -1) {
        printf("Error: One or both devices not found.\n");
        return;
    }

    if (network->devices[device1Index].connectedCount >= MAX_DEVICES || 
        network->devices[device2Index].connectedCount >= MAX_DEVICES) {
        printf("Error: Connection limit reached for one of the devices.\n");
        return;
    }

    network->devices[device1Index].connectedDevices[network->devices[device1Index].connectedCount++] = device2Index;
    network->devices[device2Index].connectedDevices[network->devices[device2Index].connectedCount++] = device1Index;
    printf("Connected %s to %s.\n", device1Name, device2Name);
}

void displayNetworkTopology(const NetworkTopology* network) {
    printf("Network Topology:\n");
    for (int i = 0; i < network->deviceCount; i++) {
        printf("Device Name: %s, IP: %s\n", network->devices[i].name, network->devices[i].ipAddress);
        if (network->devices[i].connectedCount > 0) {
            printf("  Connected to: ");
            for (int j = 0; j < network->devices[i].connectedCount; j++) {
                int connIndex = network->devices[i].connectedDevices[j];
                printf("%s ", network->devices[connIndex].name);
            }
            printf("\n");
        }
    }
}

void freeNetworkTopology(NetworkTopology* network) {
    // Currently not used, but included for cleanup if needed in the future.
    for (int i = 0; i < network->deviceCount; i++) {
        // Placeholder for device-specific cleanup if necessary
    }
}

int main() {
    NetworkTopology network;
    initializeNetworkTopology(&network);

    addDevice(&network, "Router", "192.168.1.1");
    addDevice(&network, "Switch", "192.168.1.2");
    addDevice(&network, "Camera", "192.168.1.3");
    addDevice(&network, "PC-A", "192.168.1.4");
    addDevice(&network, "PC-B", "192.168.1.5");

    connectDevices(&network, "Router", "Switch");
    connectDevices(&network, "Switch", "Camera");
    connectDevices(&network, "Switch", "PC-A");
    connectDevices(&network, "Switch", "PC-B");

    displayNetworkTopology(&network);
    freeNetworkTopology(&network);

    return 0;
}