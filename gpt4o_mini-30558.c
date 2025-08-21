//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define MAX_CONNECTIONS 10

typedef struct {
    char name[50];
    char type[20]; // e.g., "Router", "Switch", "PC"
    int connections[MAX_CONNECTIONS];
    int conn_count;
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int device_count;
} NetworkTopology;

void initialize_topology(NetworkTopology *topology) {
    topology->device_count = 0;
}

void add_device(NetworkTopology *topology, const char* name, const char* type) {
    if (topology->device_count >= MAX_DEVICES) {
        printf("Error: Maximum device limit reached.\n");
        return;
    }
    Device new_device;
    strcpy(new_device.name, name);
    strcpy(new_device.type, type);
    new_device.conn_count = 0;
    topology->devices[topology->device_count] = new_device;
    topology->device_count++;
}

void add_connection(NetworkTopology *topology, const char* device1, const char* device2) {
    int idx1 = -1, idx2 = -1;
    
    for (int i = 0; i < topology->device_count; i++) {
        if (strcmp(topology->devices[i].name, device1) == 0) {
            idx1 = i;
        }
        if (strcmp(topology->devices[i].name, device2) == 0) {
            idx2 = i;
        }
    }
    
    if (idx1 == -1 || idx2 == -1) {
        printf("Error: One or both devices not found.\n");
        return;
    }
    
    if (topology->devices[idx1].conn_count < MAX_CONNECTIONS && 
        topology->devices[idx2].conn_count < MAX_CONNECTIONS) {
        topology->devices[idx1].connections[topology->devices[idx1].conn_count++] = idx2;
        topology->devices[idx2].connections[topology->devices[idx2].conn_count++] = idx1;
    } else {
        printf("Error: One or both devices have reached max connection limit.\n");
    }
}

void display_topology(NetworkTopology *topology) {
    printf("Network Topology:\n");
    for (int i = 0; i < topology->device_count; i++) {
        printf("Device: %s (%s)\n", topology->devices[i].name, topology->devices[i].type);
        if (topology->devices[i].conn_count > 0) {
            printf("  Connections: ");
            for (int j = 0; j < topology->devices[i].conn_count; j++) {
                printf("%s ", topology->devices[topology->devices[i].connections[j]].name);
            }
            printf("\n");
        }
    }
}

int main() {
    NetworkTopology my_network;
    initialize_topology(&my_network);
    
    add_device(&my_network, "Router1", "Router");
    add_device(&my_network, "Switch1", "Switch");
    add_device(&my_network, "PC1", "PC");
    add_device(&my_network, "PC2", "PC");
    
    add_connection(&my_network, "Router1", "Switch1");
    add_connection(&my_network, "Switch1", "PC1");
    add_connection(&my_network, "Switch1", "PC2");

    display_topology(&my_network);
    
    return 0;
}