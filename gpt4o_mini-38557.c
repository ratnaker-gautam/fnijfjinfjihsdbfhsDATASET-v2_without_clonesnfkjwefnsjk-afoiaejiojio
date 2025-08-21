//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 50
#define MAX_CONNECTIONS 100

typedef struct {
    char name[50];
    char type[20]; // e.g., Router, Switch, Server
    char ip_address[16];
    int connection_count;
    int connections[MAX_CONNECTIONS]; // Indices of connected devices
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int device_count;
} Network;

void add_device(Network *network, const char *name, const char *type, const char *ip_address) {
    if (network->device_count >= MAX_DEVICES) {
        printf("Maximum device limit reached!\n");
        return;
    }
    strcpy(network->devices[network->device_count].name, name);
    strcpy(network->devices[network->device_count].type, type);
    strcpy(network->devices[network->device_count].ip_address, ip_address);
    network->devices[network->device_count].connection_count = 0;
    network->device_count++;
    printf("Device %s of type %s added with IP: %s\n", name, type, ip_address);
}

void connect_devices(Network *network, int index1, int index2) {
    if (index1 >= network->device_count || index2 >= network->device_count || index1 == index2) {
        printf("Invalid device indices!\n");
        return;
    }
    network->devices[index1].connections[network->devices[index1].connection_count++] = index2;
    network->devices[index2].connections[network->devices[index2].connection_count++] = index1;
    printf("Connected %s with %s\n", network->devices[index1].name, network->devices[index2].name);
}

void display_network(const Network *network) {
    printf("\n--- Network Topology ---\n");
    for (int i = 0; i < network->device_count; i++) {
        printf("Device Name: %s | Type: %s | IP: %s\n", network->devices[i].name, network->devices[i].type, network->devices[i].ip_address);
        printf("Connections: ");
        for (int j = 0; j < network->devices[i].connection_count; j++) {
            printf("%s (%s) ", network->devices[network->devices[i].connections[j]].name, network->devices[network->devices[i].connections[j]].type);
        }
        printf("\n");
    }
}

void visualize_network(const Network *network) {
    printf("\n--- Network Visualization ---\n");
    for (int i = 0; i < network->device_count; i++) {
        printf("Device: %s\n", network->devices[i].name);
        for (int j = 0; j < network->devices[i].connection_count; j++) {
            printf("    -- connected to --> %s\n", network->devices[network->devices[i].connections[j]].name);
        }
    }
}

int main() {
    Network network;
    network.device_count = 0;

    add_device(&network, "QuantumRouter1", "Router", "192.168.1.1");
    add_device(&network, "HyperSwitch1", "Switch", "192.168.1.2");
    add_device(&network, "DataServer1", "Server", "192.168.1.3");
    add_device(&network, "IoTDevice1", "IoT", "192.168.1.10");
    add_device(&network, "IoTDevice2", "IoT", "192.168.1.11");

    connect_devices(&network, 0, 1);
    connect_devices(&network, 1, 2);
    connect_devices(&network, 0, 3);
    connect_devices(&network, 3, 4);

    display_network(&network);
    visualize_network(&network);

    return 0;
}