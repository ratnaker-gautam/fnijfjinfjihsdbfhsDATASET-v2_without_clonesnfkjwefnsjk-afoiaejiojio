//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <ctype.h>
#include <errno.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[BUFFER_SIZE];
    int signal_strength;
} NetworkInfo;

NetworkInfo wifi_networks[MAX_NETWORKS];
int network_count = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* analyze_signal(void* arg) {
    FILE* fp;
    char buffer[BUFFER_SIZE];
    
    // Command to fetch Wi-Fi networks
    const char* command = "nmcli -t -f SSID,SIGNAL dev wifi";

    // Execute command
    if ((fp = popen(command, "r")) == NULL) {
        perror("Failed to run command");
        pthread_exit(NULL);
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char ssid[BUFFER_SIZE];
        int signal_strength;

        // Parse the output
        if (sscanf(buffer, "%[^:]:%d", ssid, &signal_strength) == 2) {
            pthread_mutex_lock(&mutex);
            if (network_count < MAX_NETWORKS) {
                strncpy(wifi_networks[network_count].ssid, ssid, BUFFER_SIZE);
                wifi_networks[network_count].signal_strength = signal_strength;
                network_count++;
            }
            pthread_mutex_unlock(&mutex);
        }
    }

    // Close the command stream
    pclose(fp);
    pthread_exit(NULL);
}

void display_networks() {
    printf("\nWi-Fi Networks Found:\n");
    printf("%-30s %s\n", "SSID", "Signal Strength (dBm)");
    printf("---------------------------------------------------\n");

    pthread_mutex_lock(&mutex);
    for (int i = 0; i < network_count; i++) {
        printf("%-30s %d\n", wifi_networks[i].ssid, wifi_networks[i].signal_strength);
    }
    pthread_mutex_unlock(&mutex);
}

int main() {
    pthread_t thread_id;

    // Create a thread to analyze the Wi-Fi signal
    if (pthread_create(&thread_id, NULL, analyze_signal, NULL) != 0) {
        fprintf(stderr, "Error creating thread: %s\n", strerror(errno));
        return 1;
    }

    // Wait for the thread to finish
    pthread_join(thread_id, NULL);

    // Display the networks
    display_networks();

    return 0;
}