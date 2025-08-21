//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50

// Device structure
typedef struct Device {
    char name[MAX_NAME_LEN];
    struct Connection* connections;
    struct Device* next;
} Device;

// Connection structure
typedef struct Connection {
    struct Device* device;
    struct Connection* next;
} Connection;

// Function prototypes
Device* create_device(const char* name);
void add_connection(Device* device1, Device* device2);
void print_topology(Device* network);
void free_network(Device* network);

int main() {
    Device* network = NULL;
    Device* router = create_device("Router");
    Device* switch1 = create_device("Switch1");
    Device* switch2 = create_device("Switch2");
    Device* pc1 = create_device("PC1");
    Device* pc2 = create_device("PC2");
    
    // Build network
    add_connection(router, switch1);
    add_connection(router, switch2);
    add_connection(switch1, pc1);
    add_connection(switch1, pc2);
    
    // Add devices to network
    router->next = switch1;
    switch1->next = switch2;
    switch2->next = pc1;
    pc1->next = pc2;

    // Print the network topology
    printf("Network Topology:\n");
    print_topology(router);
    
    // Free allocated memory
    free_network(router);
    return 0;
}

// Create a new device
Device* create_device(const char* name) {
    Device* new_device = (Device*)malloc(sizeof(Device));
    if (new_device == NULL) {
        perror("Failed to allocate memory for device");
        exit(EXIT_FAILURE);
    }
    strncpy(new_device->name, name, MAX_NAME_LEN);
    new_device->connections = NULL;
    new_device->next = NULL;
    return new_device;
}

// Add a connection between two devices
void add_connection(Device* device1, Device* device2) {
    Connection* new_connection = (Connection*)malloc(sizeof(Connection));
    if (new_connection == NULL) {
        perror("Failed to allocate memory for connection");
        exit(EXIT_FAILURE);
    }
    new_connection->device = device2;
    new_connection->next = device1->connections;
    device1->connections = new_connection;
}

// Print network topology
void print_topology(Device* network) {
    Device* current_device = network;
    
    while (current_device != NULL) {
        printf("Device: %s\n", current_device->name);
        Connection* conn = current_device->connections;
        
        if (conn == NULL) {
            printf("  No connections.\n");
        } else {
            printf("  Connections:\n");
            while (conn != NULL) {
                printf("    -> %s\n", conn->device->name);
                conn = conn->next;
            }
        }
        current_device = current_device->next;
    }
}

// Free allocated memory in the network
void free_network(Device* network) {
    Device* current_device = network;
    while (current_device != NULL) {
        Connection* conn = current_device->connections;
        while (conn != NULL) {
            Connection* temp = conn;
            conn = conn->next;
            free(temp);
        }
        Device* temp_device = current_device;
        current_device = current_device->next;
        free(temp_device);
    }
}