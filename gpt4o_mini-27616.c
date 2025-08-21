//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int id;
    int connected[MAX_DEVICES];
} Device;

void initialize_device(Device *device, int id, const char *name) {
    device->id = id;
    strcpy(device->name, name);
    for (int i = 0; i < MAX_DEVICES; i++) {
        device->connected[i] = 0;
    }
}

void connect_devices(Device *dev1, Device *dev2) {
    dev1->connected[dev2->id] = 1; 
    dev2->connected[dev1->id] = 1; 
}

void display_topology(Device devices[], int count) {
    printf("\nNetwork Topology:\n");
    printf("-------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%s (ID: %d)\n", devices[i].name, devices[i].id);
        printf("Connected to: ");
        for (int j = 0; j < count; j++) {
            if (devices[i].connected[j]) {
                printf("%s (ID: %d) ", devices[j].name, devices[j].id);
            }
        }
        printf("\n\n");
    }
}

int main() {
    Device devices[MAX_DEVICES];

    initialize_device(&devices[0], 0, "RouterA");
    initialize_device(&devices[1], 1, "SwitchA");
    initialize_device(&devices[2], 2, "PC1");
    initialize_device(&devices[3], 3, "PC2");
    initialize_device(&devices[4], 4, "ServerA");
    initialize_device(&devices[5], 5, "AccessPointA");
    
    connect_devices(&devices[0], &devices[1]);
    connect_devices(&devices[1], &devices[2]);
    connect_devices(&devices[1], &devices[3]);
    connect_devices(&devices[0], &devices[4]);
    connect_devices(&devices[4], &devices[1]);
    connect_devices(&devices[1], &devices[5]);

    int total_devices = 6;
    display_topology(devices, total_devices);

    printf("Press Enter to exit...");
    getchar(); // Simple way to wait for user input before exiting

    return 0;
}