//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Structure to represent a network device
typedef struct device {
    char name[10];
    int num_neighbors;
    struct device *neighbors[10];
} device;

// Function to create a new network device
device *create_device(char *name) {
    device *new_device = (device *)malloc(sizeof(device));
    strcpy(new_device->name, name);
    new_device->num_neighbors = 0;
    return new_device;
}

// Function to connect two network devices
void connect_devices(device *dev1, device *dev2) {
    dev1->neighbors[dev1->num_neighbors++] = dev2;
    dev2->neighbors[dev2->num_neighbors++] = dev1;
}

// Function to print the network topology
void print_topology(device *root) {
    printf("%s\n", root->name);
    for (int i = 0; i < root->num_neighbors; i++) {
        print_topology(root->neighbors[i]);
    }
}

// Function to find the diameter of a network
int find_diameter(device *root) {
    int max_depth = 0;
    int depth = 0;
    find_diameter_helper(root, &depth, &max_depth);
    return max_depth;
}

// Helper function to find the diameter of a network
void find_diameter_helper(device *root, int *depth, int *max_depth) {
    *depth += 1;
    if (*depth > *max_depth) {
        *max_depth = *depth;
    }
    for (int i = 0; i < root->num_neighbors; i++) {
        find_diameter_helper(root->neighbors[i], depth, max_depth);
    }
    *depth -= 1;
}

// Main function
int main() {
    // Create a network of devices
    device *dev1 = create_device("dev1");
    device *dev2 = create_device("dev2");
    device *dev3 = create_device("dev3");
    device *dev4 = create_device("dev4");
    device *dev5 = create_device("dev5");
    connect_devices(dev1, dev2);
    connect_devices(dev1, dev3);
    connect_devices(dev2, dev4);
    connect_devices(dev3, dev4);
    connect_devices(dev4, dev5);

    // Print the network topology
    print_topology(dev1);

    // Find the diameter of the network
    int diameter = find_diameter(dev1);
    printf("The diameter of the network is %d\n", diameter);

    return 0;
}