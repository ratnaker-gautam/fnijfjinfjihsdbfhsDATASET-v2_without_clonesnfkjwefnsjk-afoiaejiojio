//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 50
#define MAX_NAME_LENGTH 30

typedef struct Device {
    char name[MAX_NAME_LENGTH];
    char ip_address[16];
    int is_connected; // 1 for connected, 0 for not
} Device;

typedef struct Network {
    Device devices[MAX_DEVICES];
    int device_count;
} Network;

void initialize_network(Network *network) {
    network->device_count = 0;
}

void add_device(Network *network, const char *name, const char *ip_address) {
    if (network->device_count < MAX_DEVICES) {
        strncpy(network->devices[network->device_count].name, name, MAX_NAME_LENGTH);
        strncpy(network->devices[network->device_count].ip_address, ip_address, 16);
        network->devices[network->device_count].is_connected = 0; // Initially not connected
        network->device_count++;
    } else {
        printf("Network is full! Cannot add more devices.\n");
    }
}

void connect_device(Network *network, const char *name) {
    for (int i = 0; i < network->device_count; i++) {
        if (strcmp(network->devices[i].name, name) == 0) {
            network->devices[i].is_connected = 1;
            printf("Device %s connected successfully.\n", name);
            return;
        }
    }
    printf("Device %s not found in the network.\n", name);
}

void disconnect_device(Network *network, const char *name) {
    for (int i = 0; i < network->device_count; i++) {
        if (strcmp(network->devices[i].name, name) == 0) {
            network->devices[i].is_connected = 0;
            printf("Device %s disconnected successfully.\n", name);
            return;
        }
    }
    printf("Device %s not found in the network.\n", name);
}

void display_network(const Network *network) {
    printf("Current Network Topology:\n");
    printf("-------------------------\n");
    for (int i = 0; i < network->device_count; i++) {
        printf("Device Name: %s, IP Address: %s, Status: %s\n",
               network->devices[i].name,
               network->devices[i].ip_address,
               network->devices[i].is_connected ? "Connected" : "Disconnected");
    }
    printf("-------------------------\n");
}

int main() {
    Network my_network;
    initialize_network(&my_network);

    add_device(&my_network, "Router", "192.168.1.1");
    add_device(&my_network, "Laptop", "192.168.1.2");
    add_device(&my_network, "Desktop", "192.168.1.3");
    add_device(&my_network, "Smartphone", "192.168.1.4");

    display_network(&my_network);

    connect_device(&my_network, "Router");
    connect_device(&my_network, "Laptop");

    display_network(&my_network);

    disconnect_device(&my_network, "Router");
    connect_device(&my_network, "Desktop");

    display_network(&my_network);

    // Add some more devices
    add_device(&my_network, "Printer", "192.168.1.5");
    add_device(&my_network, "Camera", "192.168.1.6");

    connect_device(&my_network, "Printer");
    connect_device(&my_network, "Camera");

    display_network(&my_network);

    return 0;
}