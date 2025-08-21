//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char ip_address[16];
    int connected_devices[MAX_DEVICES];
    int connected_count;
} Device;

void initialize_device(Device *device, const char *name, const char *ip) {
    strncpy(device->name, name, MAX_NAME_LENGTH - 1);
    device->name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null termination
    strncpy(device->ip_address, ip, sizeof(device->ip_address) - 1);
    device->ip_address[15] = '\0'; // Ensure null termination
    device->connected_count = 0;
}

void connect_devices(Device *src, Device *dst) {
    if (src->connected_count < MAX_DEVICES) {
        src->connected_devices[src->connected_count] = dst->connected_count;
        src->connected_count++;
    } else {
        printf("Max connections reached for device: %s\n", src->name);
    }
}

void display_device_info(const Device *device) {
    printf("Device Name: %s\n", device->name);
    printf("IP Address: %s\n", device->ip_address);
    printf("Connected Devices: ");
    for (int i = 0; i < device->connected_count; i++) {
        printf("%d ", device->connected_devices[i]);
    }
    printf("\n");
}

void display_network_topology(Device devices[], int device_count) {
    printf("Network Topology:\n");
    for (int i = 0; i < device_count; i++) {
        display_device_info(&devices[i]);
        printf("---------------------\n");
    }
}

int main() {
    Device devices[MAX_DEVICES];
    int device_count = 0;

    initialize_device(&devices[device_count++], "Router", "192.168.1.1");
    initialize_device(&devices[device_count++], "Switch", "192.168.1.2");
    initialize_device(&devices[device_count++], "PC1", "192.168.1.10");
    initialize_device(&devices[device_count++], "PC2", "192.168.1.11");

    connect_devices(&devices[0], &devices[1]); // Router to Switch
    connect_devices(&devices[1], &devices[2]); // Switch to PC1
    connect_devices(&devices[1], &devices[3]); // Switch to PC2

    display_network_topology(devices, device_count);

    return 0;
}