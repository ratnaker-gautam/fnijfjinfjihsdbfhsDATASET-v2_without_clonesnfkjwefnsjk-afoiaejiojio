//Code Llama-13B DATASET v1.0 Category: Intrusion detection system ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFSIZE 1024
#define IP_ADDR_LEN 16
#define MAC_ADDR_LEN 18
#define DEVICE_ID_LEN 12

typedef struct {
    char ip_addr[IP_ADDR_LEN];
    char mac_addr[MAC_ADDR_LEN];
    char device_id[DEVICE_ID_LEN];
} device_info;

int main() {
    // Initialize device list
    device_info devices[10];
    memset(devices, 0, sizeof(devices));

    // Read from input file
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        perror("Failed to open input file");
        return 1;
    }

    // Read device information from input file
    while (fgets(devices[0].ip_addr, IP_ADDR_LEN, fp) != NULL) {
        fgets(devices[0].mac_addr, MAC_ADDR_LEN, fp);
        fgets(devices[0].device_id, DEVICE_ID_LEN, fp);
    }

    // Check for new devices
    for (int i = 0; i < 10; i++) {
        if (devices[i].ip_addr[0] == 0) {
            break;
        }
        printf("New device detected: %s\n", devices[i].device_id);
    }

    // Check for device changes
    for (int i = 0; i < 10; i++) {
        if (devices[i].ip_addr[0] == 0) {
            break;
        }
        if (strcmp(devices[i].mac_addr, devices[i].device_id) == 0) {
            printf("Device %s has changed its MAC address\n", devices[i].device_id);
        }
    }

    // Check for device removals
    for (int i = 0; i < 10; i++) {
        if (devices[i].ip_addr[0] == 0) {
            break;
        }
        if (strcmp(devices[i].mac_addr, devices[i].device_id) != 0) {
            printf("Device %s has been removed\n", devices[i].device_id);
        }
    }

    return 0;
}