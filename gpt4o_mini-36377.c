//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <ctype.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[BUFFER_SIZE];
} Network;

Network networks[MAX_NETWORKS];
int network_count = 0;
pthread_mutex_t mutex;

void *scan_networks(void *arg) {
    FILE *fp;
    char command[BUFFER_SIZE];
    
    // The command to list Wi-Fi networks
    sprintf(command, "sudo iwlist scanning 2>/dev/null");
    
    // Open the process for reading
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("popen");
        return NULL;
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID") != NULL) {
            char *ssid_start = strchr(buffer, '\"') + 1; // Find the first quote
            char *ssid_end = strchr(ssid_start, '\"');   // Find the closing quote
            if (ssid_end != NULL) {
                // Extract the SSID
                *ssid_end = '\0'; // Replace closing quote with null terminator
                
                pthread_mutex_lock(&mutex);
                // Avoid adding duplicates
                for (int i = 0; i < network_count; i++) {
                    if (strcmp(networks[i].ssid, ssid_start) == 0) {
                        pthread_mutex_unlock(&mutex);
                        break;
                    }
                }
                if (network_count < MAX_NETWORKS) {
                    strcpy(networks[network_count++].ssid, ssid_start);
                }
                pthread_mutex_unlock(&mutex);
            }
        }
    }

    // Close the process
    pclose(fp);
    return NULL;
}

void print_networks() {
    pthread_mutex_lock(&mutex);
    printf("Available Wi-Fi Networks:\n");
    for (int i = 0; i < network_count; i++) {
        printf("- %s\n", networks[i].ssid);
    }
    pthread_mutex_unlock(&mutex);
}

int main() {
    pthread_t scanner_thread;
    
    // Initialize the mutex
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        printf("Mutex initialization failed.\n");
        return 1;
    }

    // Create the network scanning thread
    if (pthread_create(&scanner_thread, NULL, scan_networks, NULL) != 0) {
        printf("Failed to create thread.\n");
        return 1;
    }

    // Wait for the scanning thread to complete
    pthread_join(scanner_thread, NULL);

    // Print the scanned networks
    print_networks();

    // Cleanup
    pthread_mutex_destroy(&mutex);
    return 0;
}