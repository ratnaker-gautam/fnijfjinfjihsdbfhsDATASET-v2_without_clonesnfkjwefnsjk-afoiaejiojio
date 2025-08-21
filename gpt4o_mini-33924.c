//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int connections[MAX_DEVICES]; // Array to hold indices of connected devices
    int connection_count;
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int device_count;
} Network;

void initialize_network(Network *network) {
    network->device_count = 0;
}

void add_device(Network *network, const char *name) {
    if (network->device_count < MAX_DEVICES) {
        strcpy(network->devices[network->device_count].name, name);
        network->devices[network->device_count].connection_count = 0;
        network->device_count++;
        printf("Device %s added to the network!\n", name);
    } else {
        printf("Max devices reached! Cannot add %s.\n", name);
    }
}

void connect_devices(Network *network, const char *name1, const char *name2) {
    int index1 = -1, index2 = -1;

    for (int i = 0; i < network->device_count; i++) {
        if (strcmp(network->devices[i].name, name1) == 0) {
            index1 = i;
        }
        if (strcmp(network->devices[i].name, name2) == 0) {
            index2 = i;
        }
    }

    if (index1 != -1 && index2 != -1) {
        network->devices[index1].connections[network->devices[index1].connection_count++] = index2;
        network->devices[index2].connections[network->devices[index2].connection_count++] = index1;
        printf("Connected %s and %s!\n", name1, name2);
    } else {
        printf("Connection failed! Ensure both devices exist in the network.\n");
    }
}

void display_topology(Network *network) {
    printf("\n✨✨ Network Topology ✨✨\n");
    printf("========================================\n");
    for (int i = 0; i < network->device_count; i++) {
        printf("Device: %-15s | Connected to: ", network->devices[i].name);
        for (int j = 0; j < network->devices[i].connection_count; j++) {
            printf("%s ", network->devices[network->devices[i].connections[j]].name);
        }
        printf("\n");
    }
    printf("========================================\n");
}

int main() {
    Network myNetwork;
    initialize_network(&myNetwork);

    // Adding devices
    add_device(&myNetwork, "Router");
    add_device(&myNetwork, "Switch1");
    add_device(&myNetwork, "PC1");
    add_device(&myNetwork, "PC2");
    add_device(&myNetwork, "Server");

    // Creating connections
    connect_devices(&myNetwork, "Router", "Switch1");
    connect_devices(&myNetwork, "Switch1", "PC1");
    connect_devices(&myNetwork, "Switch1", "PC2");
    connect_devices(&myNetwork, "Router", "Server");

    // Displaying the network topology
    display_topology(&myNetwork);

    return 0;
}