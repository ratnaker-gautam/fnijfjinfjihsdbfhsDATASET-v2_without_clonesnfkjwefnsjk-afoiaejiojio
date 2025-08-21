//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>
#include <ifaddrs.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <linux/if_ether.h>
#include <sys/types.h>
#include <netinet/ether.h>
#include <fcntl.h>

#define MAX_NETWORKS 100
#define SCAN_THREADS 5
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[32];
    char bssid[18];
    int signal_strength;
} Network;

Network networks[MAX_NETWORKS];
int net_count = 0;
pthread_mutex_t lock;

void *scan_networks(void *arg) {
    char command[BUFFER_SIZE];
    FILE *fp;

    snprintf(command, sizeof(command), "iw dev wlan0 scan | grep 'SSID\\|signal\\|BSSID'");

    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return NULL;
    }

    char line[BUFFER_SIZE];
    char ssid[32], bssid[18];
    int signal_strength = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, "BSSID") != NULL) {
            sscanf(line, " BSSID: %s", bssid);
        } else if (strstr(line, "SSID") != NULL) {
            sscanf(line, " SSID: %[^\n]", ssid);
        } else if (strstr(line, "signal") != NULL) {
            sscanf(line, " signal: %d", &signal_strength);
            // Lock to protect shared resource
            pthread_mutex_lock(&lock);
            if (net_count < MAX_NETWORKS) {
                strcpy(networks[net_count].ssid, ssid);
                strcpy(networks[net_count].bssid, bssid);
                networks[net_count].signal_strength = signal_strength;
                net_count++;
            }
            pthread_mutex_unlock(&lock);
        }
    }

    pclose(fp);
    return NULL;
}

void print_networks() {
    printf("Available Networks:\n");
    printf("SSID                          BSSID               Signal Strength\n");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < net_count; i++) {
        printf("%-30s %-20s %d dBm\n", networks[i].ssid, networks[i].bssid, networks[i].signal_strength);
    }
}

int main() {
    pthread_t threads[SCAN_THREADS];
    pthread_mutex_init(&lock, NULL);

    // Start multiple threads to scan networks
    for (int i = 0; i < SCAN_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, scan_networks, NULL) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < SCAN_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_networks();

    pthread_mutex_destroy(&lock);
    return 0;
}