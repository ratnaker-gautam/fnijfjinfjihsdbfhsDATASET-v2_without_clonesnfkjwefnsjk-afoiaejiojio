//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_DEVICES 255
#define IP_BASE "192.168.1."

typedef struct {
    char ip[16];
    int alive;
} NetworkDevice;

void pingDevice(NetworkDevice *device) {
    char command[50];
    snprintf(command, sizeof(command), "ping -c 1 -W 1 %s > /dev/null 2>&1", device->ip);
    device->alive = system(command) == 0;
}

void printTopology(NetworkDevice devices[], int count) {
    printf("\nNetwork Topology:\n");
    printf("------------------\n");
    for (int i = 0; i < count; i++) {
        if (devices[i].alive) {
            printf("Device Found: %s is online.\n", devices[i].ip);
        } else {
            printf("Device: %s is offline.\n", devices[i].ip);
        }
    }
    printf("------------------\n");
}

void discoverDevices(NetworkDevice devices[], int *deviceCount) {
    for (int i = 1; i <= MAX_DEVICES; i++) {
        snprintf(devices[*deviceCount].ip, sizeof(devices[*deviceCount].ip), "%s%d", IP_BASE, i);
        pingDevice(&devices[*deviceCount]);
        (*deviceCount)++;
    }
}

int main() {
    NetworkDevice devices[MAX_DEVICES];
    int deviceCount = 0;

    printf("Starting Network Topology Discovery...\n");

    discoverDevices(devices, &deviceCount);

    printTopology(devices, deviceCount);

    return 0;
}