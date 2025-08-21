//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define NAME_LENGTH 20

typedef struct Device {
    char name[NAME_LENGTH];
    struct Device* connections[MAX_DEVICES];
    int connectionCount;
} Device;

Device* devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char* name) {
    if (deviceCount >= MAX_DEVICES) {
        printf("Device limit reached! Cannot add more devices.\n");
        return;
    }
    Device* newDevice = (Device*)malloc(sizeof(Device));
    strncpy(newDevice->name, name, NAME_LENGTH);
    newDevice->connectionCount = 0;
    devices[deviceCount++] = newDevice;
    printf("Device %s added successfully!\n", name);
}

void connectDevices(const char* name1, const char* name2) {
    Device* dev1 = NULL;
    Device* dev2 = NULL;

    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i]->name, name1) == 0) {
            dev1 = devices[i];
        }
        if (strcmp(devices[i]->name, name2) == 0) {
            dev2 = devices[i];
        }
    }

    if (dev1 && dev2) {
        dev1->connections[dev1->connectionCount++] = dev2;
        dev2->connections[dev2->connectionCount++] = dev1;
        printf("Connected %s and %s.\n", name1, name2);
    } else {
        printf("One or both devices not found!\n");
    }
}

void displayTopology() {
    printf("\nNetwork Topology:\n");
    for (int i = 0; i < deviceCount; i++) {
        Device* device = devices[i];
        printf("Device: %s\n", device->name);
        printf("Connections: ");
        for (int j = 0; j < device->connectionCount; j++) {
            printf("%s ", device->connections[j]->name);
        }
        printf("\n");
    }
}

int main() {
    char command[50];
    char name1[NAME_LENGTH], name2[NAME_LENGTH];

    while (1) {
        printf("\nAvailable commands: add, connect, display, exit\n");
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline

        if (strcmp(command, "add") == 0) {
            printf("Enter device name: ");
            fgets(name1, sizeof(name1), stdin);
            name1[strcspn(name1, "\n")] = 0;  // Remove newline
            addDevice(name1);
        } else if (strcmp(command, "connect") == 0) {
            printf("Enter first device name: ");
            fgets(name1, sizeof(name1), stdin);
            name1[strcspn(name1, "\n")] = 0;  // Remove newline
            printf("Enter second device name: ");
            fgets(name2, sizeof(name2), stdin);
            name2[strcspn(name2, "\n")] = 0;  // Remove newline
            connectDevices(name1, name2);
        } else if (strcmp(command, "display") == 0) {
            displayTopology();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Network Topology Mapper. Goodbye!\n");
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }
    }

    // Free allocated memory
    for (int i = 0; i < deviceCount; i++) {
        free(devices[i]);
    }

    return 0;
}