//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <errno.h>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <net/if.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LENGTH 32

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
    int channel;
} Network;

Network networks[MAX_NETWORKS];
int network_count = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *scan_network(void *arg);
void display_networks();
void clean_up();

int main() {
    pthread_t tid[5]; // Create 5 threads to scan networks in parallel
    int thread_count = 5;

    for (int i = 0; i < thread_count; i++) {
        if (pthread_create(&tid[i], NULL, scan_network, NULL) != 0) {
            fprintf(stderr, "Failed to create thread: %s\n", strerror(errno));
            clean_up();
            return 1;
        }
    }

    for (int i = 0; i < thread_count; i++) {
        pthread_join(tid[i], NULL);
    }

    display_networks();
    clean_up();
    return 0;
}

void *scan_network(void *arg) {
    // Simulated scanning of networks (you can replace this with actual scan logic)
    for (int i = 0; i < 20; i++) {
        pthread_mutex_lock(&mutex);
        if (network_count < MAX_NETWORKS) {
            snprintf(networks[network_count].ssid, MAX_SSID_LENGTH, "SSID_%d", network_count);
            networks[network_count].signal_strength = rand() % 100; // Random signal strength
            networks[network_count].channel = (rand() % 14) + 1;  // Random channel from 1-14
            network_count++;
        }
        pthread_mutex_unlock(&mutex);
        usleep(100000); // Simulate time taken to scan networks
    }
    return NULL;
}

void display_networks() {
    printf("Available Wireless Networks:\n");
    printf("========================================\n");
    printf("%-20s %-15s %-10s\n", "SSID", "Signal Strength", "Channel");
    printf("========================================\n");

    for (int i = 0; i < network_count; i++) {
        printf("%-20s %-15d %-10d\n", networks[i].ssid, networks[i].signal_strength, networks[i].channel);
    }
    printf("========================================\n");
}

void clean_up() {
    pthread_mutex_destroy(&mutex);
}