//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define MAX_DEVICES 256
#define BASE_IP "192.168.1." // Change based on your local network range

typedef struct {
    char ip[16];
    int reachable;
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

// Function to ping a device
int ping_device(const char *ip) {
    char command[64];
    sprintf(command, "ping -c 1 -W 1 %s > /dev/null 2>&1", ip);
    return system(command);
}

// Function to scan the local network for devices
void scan_network() {
    for (int i = 1; i < MAX_DEVICES; i++) {
        char ip[16];
        snprintf(ip, sizeof(ip), "%s%d", BASE_IP, i);
        
        if (ping_device(ip) == 0) {
            strncpy(devices[device_count].ip, ip, sizeof(devices[device_count].ip));
            devices[device_count].reachable = 1;
            device_count++;
            printf("Device found: %s\n", ip);
        }
    }
}

// Function to display the network topology
void display_topology() {
    printf("\nNetwork Topology:\n");
    printf("------------------\n");
    for (int i = 0; i < device_count; i++) {
        printf("IP Address: %s - Status: %s\n", devices[i].ip,
               devices[i].reachable ? "Reachable" : "Unreachable");
    }
}

int main() {
    printf("Starting Network Topology Mapper...\n");
    scan_network();
    display_topology();
    printf("Scan complete. %d devices found.\n", device_count);
    return 0;
}