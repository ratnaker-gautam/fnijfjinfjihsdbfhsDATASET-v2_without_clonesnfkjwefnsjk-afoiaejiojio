//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 256
#define INTERFACE "wlan0"  // Change to your wireless interface if necessary

typedef struct {
    char ssid[BUFFER_SIZE];
    char quality[BUFFER_SIZE];
    char encryption[BUFFER_SIZE];
} WirelessNetwork;

WirelessNetwork networks[MAX_NETWORKS];
int total_networks = 0;
pthread_mutex_t lock;

void *scan_networks(void *arg) {
    FILE *fp;
    char buffer[BUFFER_SIZE];

    // Check the available networks using iwlist
    fp = popen("iwlist " INTERFACE " scan 2>/dev/null", "r");
    if (fp == NULL) {
        perror("popen failed");
        return NULL;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Extract SSID
        if (strstr(buffer, "ESSID:") != NULL) {
            sscanf(buffer, " ESSID:\"%[^\"]\"", networks[total_networks].ssid);
        }

        // Extract Quality
        if (strstr(buffer, "Quality=") != NULL) {
            sscanf(buffer, " Quality=%[^ ]", networks[total_networks].quality);
        }

        // Extract Encryption
        if (strstr(buffer, "Encryption key:") != NULL) {
            if (strstr(buffer, "on") != NULL) {
                strcpy(networks[total_networks].encryption, "Enabled");
            } else {
                strcpy(networks[total_networks].encryption, "Disabled");
            }
            total_networks++;
            if (total_networks >= MAX_NETWORKS) {
                break; // Limit reached
            }
        }
    }

    pclose(fp);
    return NULL;
}

void display_networks() {
    printf("\nAvailable Wireless Networks:\n");
    printf("-------------------------------------------------------------\n");
    printf("%-30s %-15s %-10s\n", "SSID", "Quality", "Encryption");
    printf("-------------------------------------------------------------\n");
    
    for (int i = 0; i < total_networks; i++) {
        printf("%-30s %-15s %-10s\n", networks[i].ssid, networks[i].quality, networks[i].encryption);
    }
    printf("-------------------------------------------------------------\n");
}

int main() {
    pthread_t scan_thread;

    // Initialize the mutex lock
    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Mutex init failed\n");
        return 1;
    }

    // Launch the network scanning in a separate thread
    if (pthread_create(&scan_thread, NULL, scan_networks, NULL) != 0) {
        printf("Failed to create thread\n");
        return 1;
    }

    // Wait for the scanning thread to finish
    pthread_join(scan_thread, NULL);
    
    // Display the scanned networks
    display_networks();

    // Destroy the mutex lock
    pthread_mutex_destroy(&lock);
    
    return 0;
}