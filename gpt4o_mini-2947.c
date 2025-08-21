//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <signal.h>

#define MAX_INTERFACES 10
#define MISSING_NETWORK "The darkness of the wasteland echoes the absence of life. No networks found."
#define DISCOVERING_NETWORKS "Scanning for remnants of civilization..."
#define NETWORK_FORMAT "SSID: %-30s | Signal: %-4d dBm | MAC: %02x:%02x:%02x:%02x:%02x:%02x\n"

typedef struct {
    char ssid[32];
    int signal_strength;
    unsigned char mac[6];
} Network;

int running = 1;

void handle_signal(int sig) {
    running = 0;
    printf("\nTermination signal received. Shutting down the Network Scanner...\n");
}

void scan_networks(Network *networks, int *num_networks) {
    printf("%s\n", DISCOVERING_NETWORKS);
    sleep(2); // Simulate scanning delay

    // Simulate found networks
    strcpy(networks[0].ssid, "Wasteland_Wifi_1");
    networks[0].signal_strength = -45;
    unsigned char mac1[] = {0x00, 0x14, 0x22, 0x01, 0x23, 0x38};
    memcpy(networks[0].mac, mac1, 6);
    
    strcpy(networks[1].ssid, "Ruins_Public_Net");
    networks[1].signal_strength = -60;
    unsigned char mac2[] = {0x00, 0x14, 0x22, 0x01, 0x23, 0x39};
    memcpy(networks[1].mac, mac2, 6);
    
    *num_networks = 2; // Update with found networks number
}

void display_networks(Network *networks, int num_networks) {
    if (num_networks <= 0) {
        printf("%s\n", MISSING_NETWORK);
    } else {
        printf("Detected Networks:\n");
        for (int i = 0; i < num_networks; i++) {
            printf(NETWORK_FORMAT,
                   networks[i].ssid,
                   networks[i].signal_strength,
                   networks[i].mac[0], networks[i].mac[1],
                   networks[i].mac[2], networks[i].mac[3],
                   networks[i].mac[4], networks[i].mac[5]);
        }
    }
}

int main() {
    signal(SIGINT, handle_signal); // Handle Ctrl+C for safe exit

    Network networks[MAX_INTERFACES];
    int num_networks = 0;

    while (running) {
        scan_networks(networks, &num_networks);
        display_networks(networks, num_networks);

        printf("Waiting for new lifeforms...\n");
        sleep(5); // Wait before next scan
    }

    printf("Scanner shut down. May the lost networks find their way back...\n");
    return 0;
}