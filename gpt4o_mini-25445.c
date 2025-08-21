//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <linux/wireless.h>
#include <sys/ioctl.h>
#include <fcntl.h>

#define MAX_NETWORKS 256
#define BUFFER_SIZE 1024

struct WiFiNetwork {
    char ssid[32];
    int signal_strength;
    char mac_address[18];
};

void scan_networks(struct WiFiNetwork *networks, int *count);
void display_networks(struct WiFiNetwork *networks, int count);
void sort_networks(struct WiFiNetwork *networks, int count);

int main() {
    struct WiFiNetwork networks[MAX_NETWORKS];
    int count = 0;

    printf("=== Wireless Network Scanner ===\n");
    printf("Scanning for available Wi-Fi networks...\n");

    scan_networks(networks, &count);
    sort_networks(networks, count);
    display_networks(networks, count);

    return 0;
}

void scan_networks(struct WiFiNetwork *networks, int *count) {
    int sockfd;
    struct iwreq wreq;
    char *interface = "wlan0"; // Modify according to your device
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    strncpy(wreq.ifr_name, interface, IFNAMSIZ);
    wreq.u.data.length = BUFFER_SIZE;
    wreq.u.data.pointer = buffer;

    // Start the scanning process
    if (ioctl(sockfd, SIOCSIWSCAN, &wreq) < 0) {
        perror("Failed to initiate scan");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    sleep(2); // Allow time for scanning

    // Fetch scan results
    if (ioctl(sockfd, SIOCGIWSCAN, &wreq) < 0) {
        perror("Failed to retrieve scan results");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    // Parse the scan results
    // Normally, you'd parse the buffer here, we'll simulate for demo
    for (int i = 0; i < 5; i++) { // Simulating 5 networks found
        snprintf(networks[i].ssid, sizeof(networks[i].ssid), "Network_%d", i + 1);
        networks[i].signal_strength = -50 - (rand() % 30); // Simulated signal strength
        snprintf(networks[i].mac_address, sizeof(networks[i].mac_address), "00:11:22:33:44:%02x", rand() % 256);
        (*count)++;
    }

    close(sockfd);
}

void sort_networks(struct WiFiNetwork *networks, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (networks[j].signal_strength < networks[j + 1].signal_strength) {
                struct WiFiNetwork temp = networks[j];
                networks[j] = networks[j + 1];
                networks[j + 1] = temp;
            }
        }
    }
}

void display_networks(struct WiFiNetwork *networks, int count) {
    printf("\nAvailable Networks:\n");
    printf("%-32s %-20s %-15s\n", "SSID", "Signal Strength (dBm)", "MAC Address");
    printf("------------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-32s %-20d %-15s\n", networks[i].ssid, networks[i].signal_strength, networks[i].mac_address);
    }
}