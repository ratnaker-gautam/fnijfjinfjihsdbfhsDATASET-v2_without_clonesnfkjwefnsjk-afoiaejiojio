//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

// Structure to store network device information
typedef struct _network_device {
    char name[32];
    char ip_address[16];
    char mac_address[18];
    struct _network_device *next;
} network_device;

// Structure to store network topology information
typedef struct _network_topology {
    network_device *devices;
    int num_devices;
} network_topology;

// Function to create a new network device
network_device *create_network_device(char *name, char *ip_address, char *mac_address) {
    network_device *device = malloc(sizeof(network_device));
    if (device == NULL) {
        perror("malloc");
        return NULL;
    }
    strcpy(device->name, name);
    strcpy(device->ip_address, ip_address);
    strcpy(device->mac_address, mac_address);
    device->next = NULL;
    return device;
}

// Function to add a new network device to the topology
void add_network_device(network_topology *topology, network_device *device) {
    if (topology->devices == NULL) {
        topology->devices = device;
    } else {
        network_device *current_device = topology->devices;
        while (current_device->next != NULL) {
            current_device = current_device->next;
        }
        current_device->next = device;
    }
    topology->num_devices++;
}

// Function to print the network topology
void print_network_topology(network_topology *topology) {
    network_device *device = topology->devices;
    while (device != NULL) {
        printf("Device: %s\n", device->name);
        printf("IP Address: %s\n", device->ip_address);
        printf("MAC Address: %s\n\n", device->mac_address);
        device = device->next;
    }
}

// Function to free the memory allocated for the network topology
void free_network_topology(network_topology *topology) {
    network_device *device = topology->devices;
    while (device != NULL) {
        network_device *next_device = device->next;
        free(device);
        device = next_device;
    }
    free(topology);
}

// Main function
int main() {
    // Create a new network topology
    network_topology *topology = malloc(sizeof(network_topology));
    if (topology == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }
    topology->devices = NULL;
    topology->num_devices = 0;

    // Create some network devices
    network_device *device1 = create_network_device("eth0", "192.168.1.1", "00:11:22:33:44:55");
    network_device *device2 = create_network_device("eth1", "192.168.1.2", "00:11:22:33:44:56");
    network_device *device3 = create_network_device("eth2", "192.168.1.3", "00:11:22:33:44:57");

    // Add the network devices to the topology
    add_network_device(topology, device1);
    add_network_device(topology, device2);
    add_network_device(topology, device3);

    // Print the network topology
    print_network_topology(topology);

    // Free the memory allocated for the network topology
    free_network_topology(topology);

    return EXIT_SUCCESS;
}