//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_PACKET_SIZE 1024

// Device structure
typedef struct {
    char name[32];
    int id;
    int priority;
    int packet_size;
    int packet_count;
} device_t;

device_t devices[MAX_DEVICES];
int num_devices;

// Function to add a new device
void add_device(char *name, int id, int priority, int packet_size) {
    if (num_devices >= MAX_DEVICES) {
        printf("Error: Maximum number of devices reached.\n");
        return;
    }

    for (int i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            printf("Error: Device already exists.\n");
            return;
        }
    }

    strcpy(devices[num_devices].name, name);
    devices[num_devices].id = id;
    devices[num_devices].priority = priority;
    devices[num_devices].packet_size = packet_size;
    devices[num_devices].packet_count = 0;

    num_devices++;
}

// Function to remove a device
void remove_device(char *name) {
    for (int i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            num_devices--;

            for (int j = i; j < num_devices; j++) {
                strcpy(devices[j].name, devices[j+1].name);
                devices[j].id = devices[j+1].id;
                devices[j].priority = devices[j+1].priority;
                devices[j].packet_size = devices[j+1].packet_size;
                devices[j].packet_count = devices[j+1].packet_count;
            }

            break;
        }
    }
}

// Function to update device packet count
void update_device_packet_count(char *name, int count) {
    for (int i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].packet_count += count;
            break;
        }
    }
}

// Function to print QoS statistics
void print_qos_stats() {
    printf("Device Name\tID\tPriority\tPacket Size\tPacket Count\n");

    for (int i = 0; i < num_devices; i++) {
        printf("%s\t%d\t%d\t%d\t%d\n", devices[i].name, devices[i].id, devices[i].priority, devices[i].packet_size, devices[i].packet_count);
    }
}

int main() {
    add_device("Device 1", 1, 1, 500);
    add_device("Device 2", 2, 2, 1000);

    print_qos_stats();

    remove_device("Device 1");

    print_qos_stats();

    update_device_packet_count("Device 2", 50);

    print_qos_stats();

    return 0;
}