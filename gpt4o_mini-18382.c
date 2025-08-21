//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char ip_address[16];
    int connected_devices[MAX_DEVICES];
    int device_count;
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int device_count;
} Network;

void init_network(Network *network) {
    network->device_count = 0;
}

void add_device(Network *network, const char *name, const char *ip_address) {
    if (network->device_count >= MAX_DEVICES) {
        printf("Unable to add device: Network is full.\n");
        return;
    }

    Device new_device;
    strncpy(new_device.name, name, MAX_NAME_LENGTH);
    strncpy(new_device.ip_address, ip_address, 16);
    new_device.device_count = 0;

    network->devices[network->device_count] = new_device;
    network->device_count++;
    printf("Device added: %s (%s)\n", name, ip_address);
}

void connect_devices(Network *network, const char *device_name_1, const char *device_name_2) {
    int index1 = -1, index2 = -1;

    for (int i = 0; i < network->device_count; i++) {
        if (strcmp(network->devices[i].name, device_name_1) == 0) {
            index1 = i;
        }
        if (strcmp(network->devices[i].name, device_name_2) == 0) {
            index2 = i;
        }
    }

    if (index1 == -1 || index2 == -1) {
        printf("Unable to connect: one or both devices not found.\n");
        return;
    }

    network->devices[index1].connected_devices[network->devices[index1].device_count++] = index2;
    network->devices[index2].connected_devices[network->devices[index2].device_count++] = index1;
    printf("Connected: %s with %s\n", device_name_1, device_name_2);
}

void display_network(const Network *network) {
    printf("\nNetwork Topology:\n");
    for (int i = 0; i < network->device_count; i++) {
        const Device *d = &network->devices[i];
        printf("Device: %s, IP: %s\n", d->name, d->ip_address);
        printf("  Connected devices: ");
        for (int j = 0; j < d->device_count; j++) {
            printf("%s ", network->devices[d->connected_devices[j]].name);
        }
        printf("\n");
    }
}

void free_network(Network *network) {
    // Freeing resources if dynamically allocated in future enhancements
    // Currently, no dynamic memory was allocated
}

int main() {
    Network my_network;
    init_network(&my_network);

    add_device(&my_network, "Router", "192.168.1.1");
    add_device(&my_network, "Switch1", "192.168.1.2");
    add_device(&my_network, "PC1", "192.168.1.10");
    add_device(&my_network, "PC2", "192.168.1.11");
    add_device(&my_network, "Printer", "192.168.1.20");

    connect_devices(&my_network, "Router", "Switch1");
    connect_devices(&my_network, "Switch1", "PC1");
    connect_devices(&my_network, "Switch1", "PC2");
    connect_devices(&my_network, "Router", "Printer");

    display_network(&my_network);
    free_network(&my_network);

    return 0;
}