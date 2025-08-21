//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_SESSIONS 100

// Structure to hold device information
typedef struct {
    char name[64];
    int sessions;
    int bandwidth;
    int latency;
    int jitter;
} device_t;

// Function to initialize a device
void init_device(device_t* dev, char* name, int bw, int lat, int jit) {
    strcpy(dev->name, name);
    dev->bandwidth = bw;
    dev->latency = lat;
    dev->jitter = jit;
    dev->sessions = 0;
}

// Function to add a session to a device
void add_session(device_t* dev) {
    dev->sessions++;
}

// Function to remove a session from a device
void rem_session(device_t* dev) {
    dev->sessions--;
}

// Function to print device information
void print_device(device_t* dev) {
    printf("Device name: %s\n", dev->name);
    printf("Bandwidth: %d\n", dev->bandwidth);
    printf("Latency: %d\n", dev->latency);
    printf("Jitter: %d\n", dev->jitter);
    printf("Number of sessions: %d\n", dev->sessions);
    printf("\n");
}

// Function to print session information for all devices
void print_sessions(device_t devices[], int num_devices) {
    for (int i = 0; i < num_devices; i++) {
        printf("Device %d:\n", i);
        print_device(&devices[i]);
    }
}

int main() {
    // Initialize devices
    device_t devices[MAX_DEVICES];
    init_device(&devices[0], "Device 1", 100, 50, 10);
    init_device(&devices[1], "Device 2", 200, 20, 5);

    // Add and remove sessions
    add_session(&devices[0]);
    add_session(&devices[0]);
    rem_session(&devices[0]);
    rem_session(&devices[0]);

    // Print session information
    print_sessions(devices, 2);

    return 0;
}