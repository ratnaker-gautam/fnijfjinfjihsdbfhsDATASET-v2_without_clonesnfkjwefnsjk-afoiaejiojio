//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 256
#define TOP_NETWORK_COUNT 5
#define SLEEP_INTERVAL 5

typedef struct {
    char ssid[BUFFER_SIZE];
    int signal_strength;
} Network;

Network networks[TOP_NETWORK_COUNT];
pthread_mutex_t mutex;

void* analyze_signal_strength(void* arg) {
    while (1) {
        FILE *fp;
        char buffer[BUFFER_SIZE];
        int count = 0;

        pthread_mutex_lock(&mutex);
        // Execute iwlist command and get results
        fp = popen("iwlist scan | grep 'ESSID\\|Signal level='", "r");
        if (fp == NULL) {
            perror("popen failed");
            pthread_mutex_unlock(&mutex);
            return NULL;
        }

        while (fgets(buffer, sizeof(buffer), fp) != NULL && count < TOP_NETWORK_COUNT) {
            char ssid[BUFFER_SIZE];
            int signal_strength;

            // Parse the ESSID
            if (strstr(buffer, "ESSID") != NULL) {
                sscanf(buffer, " ESSID:\"%[^\"]\"", ssid);
            }
            // Parse the signal level
            if (strstr(buffer, "Signal level") != NULL) {
                sscanf(buffer, " Signal level=%d", &signal_strength);
                // Save the network info
                strcpy(networks[count].ssid, ssid);
                networks[count].signal_strength = signal_strength;
                count++;
            }
        }

        pclose(fp);

        // Clear the existing data for new results
        for (int i = count; i < TOP_NETWORK_COUNT; i++) {
            strcpy(networks[i].ssid, "");
            networks[i].signal_strength = 0;
        }

        pthread_mutex_unlock(&mutex);
        
        // Sleep for the defined interval
        sleep(SLEEP_INTERVAL);
    }
    return NULL;
}

void print_signal_strength() {
    while (1) {
        sleep(SLEEP_INTERVAL);
        
        pthread_mutex_lock(&mutex);
        printf("\033[H\033[J"); // Clear the console
        printf("Wi-Fi Signal Strength Analyzer\n");
        printf("-------------------------------------\n");

        for (int i = 0; i < TOP_NETWORK_COUNT; i++) {
            if (strcmp(networks[i].ssid, "") != 0) {
                int strength = networks[i].signal_strength;
                char *color;

                // Color coding based on signal strength
                if (strength < -85) {
                    color = "\033[31m"; // Red for poor signal
                } else if (strength < -60) {
                    color = "\033[33m"; // Yellow for fair signal
                } else {
                    color = "\033[32m"; // Green for good signal
                }

                printf("%sSSID: %s | Signal Strength: %d dBm\033[0m\n", color, networks[i].ssid, strength);
            }
        }
        printf("-------------------------------------\n");
        pthread_mutex_unlock(&mutex);
    }
}

int main() {
    pthread_t thread_id;
    pthread_mutex_init(&mutex, NULL);

    // Create thread for analyzing signal strength
    if (pthread_create(&thread_id, NULL, analyze_signal_strength, NULL) != 0) {
        perror("Failed to create thread");
        return 1;
    }

    // Function to print the results
    print_signal_strength();

    // Cleanup and exit
    pthread_join(thread_id, NULL);
    pthread_mutex_destroy(&mutex);
    return 0;
}