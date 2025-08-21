//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/wireless.h>

#define MAX_SSID_LEN 32
#define MAX_NETWORKS 50

// Structure to hold Wi-Fi network information
typedef struct {
    char ssid[MAX_SSID_LEN];
    int signal_strength; // in dBm
} WifiNetwork;

// Function to get the list of wireless networks and their signal strengths
int get_wifi_networks(WifiNetwork *networks, int max_networks) {
    struct iwreq wrq;
    struct iw_statistics *stats;
    int sock, num_networks = 0;

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("Socket error");
        return -1;
    }

    strncpy(wrq.ifr_name, "wlan0", IFNAMSIZ); // Assuming wlan0 as the wireless interface
    if (ioctl(sock, SIOCGIWNAME, &wrq) >= 0) {
        for (int i = 0; i < max_networks; i++) {
            snprintf(wrq.ifr_name, sizeof(wrq.ifr_name), "wlan0");
            if (ioctl(sock, SIOCGIWSTATS, &wrq) >= 0) {
                stats = (struct iw_statistics *) &wrq.u.data.pointer;

                if (stats) {
                    // Dummy data for example - in a real program, this should actually read from the hardware
                    strcpy(networks[i].ssid, "Network_");
                    sprintf(networks[i].ssid + 8, "%d", i + 1);
                    networks[i].signal_strength = stats->qual.level; // get the signal level
                    num_networks++;
                }
                if (num_networks >= max_networks) {
                    break;
                }
            }
        }
    }

    close(sock);
    return num_networks;
}

// Function to sort the networks based on signal strength
void sort_networks(WifiNetwork *networks, int num_networks) {
    for (int i = 0; i < num_networks - 1; i++) {
        for (int j = i + 1; j < num_networks; j++) {
            if (networks[i].signal_strength < networks[j].signal_strength) {
                WifiNetwork temp = networks[i];
                networks[i] = networks[j];
                networks[j] = temp;
            }
        }
    }
}

// Display the Wi-Fi networks and their signal strengths
void display_wifi_networks(WifiNetwork *networks, int num_networks) {
    printf("Available Wi-Fi Networks:\n");
    printf("SSID                            Signal Strength (dBm)\n");
    printf("-----------------------------------------------------\n");

    for (int i = 0; i < num_networks; i++) {
        printf("%-30s %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    WifiNetwork networks[MAX_NETWORKS];
    int num_networks;

    num_networks = get_wifi_networks(networks, MAX_NETWORKS);
    if (num_networks < 0) {
        fprintf(stderr, "Error retrieving Wi-Fi networks.\n");
        return EXIT_FAILURE;
    }

    sort_networks(networks, num_networks);
    display_wifi_networks(networks, num_networks);

    return EXIT_SUCCESS;
}