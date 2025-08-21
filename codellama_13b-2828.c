//Code Llama-13B DATASET v1.0 Category: Network Topology Mapper ; Style: statistical
// network_topology_mapper.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define MAX_PORTS 10

// Device struct
typedef struct {
    char name[10];
    int num_ports;
    char port_names[MAX_PORTS][10];
} device_t;

// Port struct
typedef struct {
    char name[10];
    char device_name[10];
} port_t;

// Global variables
device_t devices[MAX_DEVICES];
port_t ports[MAX_PORTS];
int num_devices = 0;
int num_ports = 0;

// Function prototypes
void print_network_topology();
void add_device(char *name);
void add_port(char *name, char *device_name);

// Main function
int main() {
    // Add some devices and ports
    add_device("Router1");
    add_port("eth0", "Router1");
    add_port("eth1", "Router1");
    add_device("Switch1");
    add_port("eth2", "Switch1");
    add_port("eth3", "Switch1");

    // Print the network topology
    print_network_topology();

    return 0;
}

// Function to print the network topology
void print_network_topology() {
    printf("Network Topology:\n");
    for (int i = 0; i < num_devices; i++) {
        printf("Device %d: %s\n", i, devices[i].name);
        for (int j = 0; j < devices[i].num_ports; j++) {
            printf("  Port %d: %s (%s)\n", j, devices[i].port_names[j], devices[i].name);
        }
    }
    printf("Number of devices: %d\n", num_devices);
    printf("Number of ports: %d\n", num_ports);
}

// Function to add a device
void add_device(char *name) {
    strcpy(devices[num_devices].name, name);
    devices[num_devices].num_ports = 0;
    num_devices++;
}

// Function to add a port
void add_port(char *name, char *device_name) {
    strcpy(ports[num_ports].name, name);
    strcpy(ports[num_ports].device_name, device_name);
    num_ports++;
}