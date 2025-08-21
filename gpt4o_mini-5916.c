//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[32];
    char quality[32];
} Network;

Network networks[MAX_NETWORKS];
int network_count = 0;
pthread_mutex_t mutex;

void* scan_networks(void* arg) {
    // Command to execute
    char* command = "iwlist wlan0 scan | grep -E 'ESSID|Quality'";
    char buffer[BUFFER_SIZE];
    FILE* pipe = popen(command, "r");
    
    if (!pipe) {
        fprintf(stderr, "Failed to run command\n");
        return NULL;
    }

    while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
        // Parsing the output
        pthread_mutex_lock(&mutex);
        if (network_count >= MAX_NETWORKS) {
            pthread_mutex_unlock(&mutex);
            break;
        }

        if (strstr(buffer, "ESSID:") != NULL) {
            char* ssid = strchr(buffer, '"') + 1;
            sscanf(ssid, "%31[^\"]", networks[network_count].ssid);
        } else if (strstr(buffer, "Quality") != NULL) {
            sscanf(buffer, "Quality=%s", networks[network_count].quality);
            network_count++;
        }
        
        pthread_mutex_unlock(&mutex);
    }

    pclose(pipe);
    return NULL;
}

void print_networks() {
    pthread_mutex_lock(&mutex);
    printf("Available Networks:\n");
    for (int i = 0; i < network_count; i++) {
        printf("SSID: %s, Quality: %s\n", networks[i].ssid, networks[i].quality);
    }
    pthread_mutex_unlock(&mutex);
}

int main() {
    pthread_t scanner_thread;

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Start scanning in a separate thread
    if (pthread_create(&scanner_thread, NULL, scan_networks, NULL) != 0) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    // Wait for the scanning thread to finish
    pthread_join(scanner_thread, NULL);

    // Print the scanned networks
    print_networks();

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}