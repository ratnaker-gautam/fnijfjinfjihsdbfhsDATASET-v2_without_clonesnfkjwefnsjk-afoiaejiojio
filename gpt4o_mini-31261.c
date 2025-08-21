//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char ip_address[MAX_NAME_LENGTH];
    int port;
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int count;
} NetworkTopology;

void init_topology(NetworkTopology *topology) {
    topology->count = 0;
}

void add_device(NetworkTopology *topology, const char *name, const char *ip_address, int port) {
    if (topology->count >= MAX_DEVICES) {
        printf("Error: Maximum devices reached. Unable to add device: %s\n", name);
        return;
    }
    strcpy(topology->devices[topology->count].name, name);
    strcpy(topology->devices[topology->count].ip_address, ip_address);
    topology->devices[topology->count].port = port;
    topology->count++;
}

void display_topology(const NetworkTopology *topology) {
    printf("Network Topology:\n");
    for (int i = 0; i < topology->count; i++) {
        printf("Device %d:\n", i + 1);
        printf("  Name: %s\n", topology->devices[i].name);
        printf("  IP Address: %s\n", topology->devices[i].ip_address);
        printf("  Port: %d\n", topology->devices[i].port);
    }
}

int find_device_index(const NetworkTopology *topology, const char *name) {
    for (int i = 0; i < topology->count; i++) {
        if (strcmp(topology->devices[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // Device not found
}

void remove_device(NetworkTopology *topology, const char *name) {
    int index = find_device_index(topology, name);
    if (index == -1) {
        printf("Error: Device %s not found in topology.\n", name);
        return;
    }
    for (int i = index; i < topology->count - 1; i++) {
        topology->devices[i] = topology->devices[i + 1];
    }
    topology->count--;
    printf("Device %s removed successfully.\n", name);
}

void edit_device(NetworkTopology *topology, const char *name, const char *new_ip, int new_port) {
    int index = find_device_index(topology, name);
    if (index == -1) {
        printf("Error: Device %s not found.\n", name);
        return;
    }
    strcpy(topology->devices[index].ip_address, new_ip);
    topology->devices[index].port = new_port;
    printf("Device %s updated successfully.\n", name);
}

void menu() {
    printf("Choose an option:\n");
    printf("1. Add Device\n");
    printf("2. Display Topology\n");
    printf("3. Remove Device\n");
    printf("4. Edit Device\n");
    printf("5. Exit\n");
}

int main() {
    NetworkTopology topology;
    init_topology(&topology);

    int choice;
    char name[MAX_NAME_LENGTH];
    char ip_address[MAX_NAME_LENGTH];
    int port;

    while (1) {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter device name: ");
                scanf("%s", name);
                printf("Enter device IP address: ");
                scanf("%s", ip_address);
                printf("Enter device port: ");
                scanf("%d", &port);
                add_device(&topology, name, ip_address, port);
                break;
            case 2:
                display_topology(&topology);
                break;
            case 3:
                printf("Enter the name of the device to remove: ");
                scanf("%s", name);
                remove_device(&topology, name);
                break;
            case 4:
                printf("Enter the device name to edit: ");
                scanf("%s", name);
                printf("Enter new IP address: ");
                scanf("%s", ip_address);
                printf("Enter new port: ");
                scanf("%d", &port);
                edit_device(&topology, name, ip_address, port);
                break;
            case 5:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}