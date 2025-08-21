//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_DEVICES 50
#define BASE_IP "192.168.1."

typedef struct {
    char ip[16];
    int isActive;
} Device;

void checkDeviceStatus(Device *device) {
    // Simulate checking the device status
    // In a real-world scenario, you may perform actual pinging
    // but here we randomly choose status
    device->isActive = rand() % 2;
}

void displayTopology(Device devices[], int count) {
    printf("Network Topology:\n");
    printf("==================\n");
    for (int i = 0; i < count; i++) {
        printf("Device IP: %s - Status: %s\n", devices[i].ip, devices[i].isActive ? "Active" : "Inactive");
    }
}

int main() {
    Device devices[MAX_DEVICES];
    int deviceCount = 0;

    // Initialize device IP addresses
    for (int i = 1; i <= MAX_DEVICES; i++) {
        snprintf(devices[deviceCount].ip, sizeof(devices[deviceCount].ip), "%s%d", BASE_IP, i);
        deviceCount++;
    }

    // Simulate checking each device status
    for (int i = 0; i < deviceCount; i++) {
        checkDeviceStatus(&devices[i]);
        usleep(50000); // 50 ms delay to simulate network delay
    }

    // Display the topology
    displayTopology(devices, deviceCount);

    return 0;
}