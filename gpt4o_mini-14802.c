//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 50
#define MAX_NAME_LENGTH 100

typedef struct Device {
    char name[MAX_NAME_LENGTH];
    char ip[16];
    int latency; // latency in milliseconds
} Device;

typedef struct Network {
    Device devices[MAX_DEVICES];
    int count;
} Network;

void addDevice(Network *network, const char *name, const char *ip, int latency) {
    if (network->count < MAX_DEVICES) {
        strcpy(network->devices[network->count].name, name);
        strcpy(network->devices[network->count].ip, ip);
        network->devices[network->count].latency = latency;
        network->count++;
    } else {
        printf("Network is full, cannot add more devices.\n");
    }
}

void displayNetwork(const Network *network) {
    printf("Network Topology:\n");
    printf("%-20s %-15s %-10s\n", "Device Name", "IP Address", "Latency");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < network->count; i++) {
        printf("%-20s %-15s %-10d ms\n", 
               network->devices[i].name, 
               network->devices[i].ip, 
               network->devices[i].latency);
    }
}

int findDeviceByIp(const Network *network, const char *ip) {
    for (int i = 0; i < network->count; i++) {
        if (strcmp(network->devices[i].ip, ip) == 0) {
            return i; // return index of found device
        }
    }
    return -1; // not found
}

void removeDevice(Network *network, const char *ip) {
    int index = findDeviceByIp(network, ip);
    if (index != -1) {
        // Shift devices to fill the gap
        for (int i = index; i < network->count - 1; i++) {
            network->devices[i] = network->devices[i + 1];
        }
        network->count--;
        printf("Device with IP %s removed from the network.\n", ip);
    } else {
        printf("Device with IP %s not found.\n", ip);
    }
}

void simulateLatency(const Network *network) {
    printf("Simulating Latency:\n");
    for (int i = 0; i < network->count; i++) {
        printf("Device %s (IP: %s) has a latency of %d ms.\n",
               network->devices[i].name, 
               network->devices[i].ip, 
               network->devices[i].latency);
        // Simple delay simulation (for example purposes)
        // In a real scenario, an actual network test would happen here.
        usleep(network->devices[i].latency * 1000); // convert ms to us
    }
}

int main() {
    Network myNetwork = { .count = 0 };
    
    // Adding devices to the network
    addDevice(&myNetwork, "Router", "192.168.1.1", 5);
    addDevice(&myNetwork, "Switch", "192.168.1.2", 2);
    addDevice(&myNetwork, "PC1", "192.168.1.10", 3);
    addDevice(&myNetwork, "PC2", "192.168.1.11", 4);
    
    displayNetwork(&myNetwork);
    
    // Simulate Latency Checking
    simulateLatency(&myNetwork);
    
    // Remove Device Simulation
    removeDevice(&myNetwork, "192.168.1.10");
    removeDevice(&myNetwork, "192.168.1.99"); // Non-existing
    
    displayNetwork(&myNetwork);
    
    return 0;
}