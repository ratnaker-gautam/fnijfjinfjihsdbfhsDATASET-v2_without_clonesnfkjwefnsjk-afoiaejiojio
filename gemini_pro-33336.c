//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <net/if.h>
#include <linux/wireless.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    // Define the wireless interface to be scanned
    char *wlan_interface = "wlan0";

    // Open the wireless interface for reading
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Get the wireless interface's current state
    struct iwreq wrq;
    memset(&wrq, 0, sizeof(wrq));
    strncpy(wrq.ifr_name, wlan_interface, IFNAMSIZ);
    if (ioctl(sock, SIOCGIWESSID, &wrq) < 0) {
        perror("ioctl");
        exit(EXIT_FAILURE);
    }

    // Print the wireless interface's current state
    printf("Current Wi-Fi network: %s\n", wrq.u.essid.pointer);

    // Get the wireless interface's signal strength
    memset(&wrq, 0, sizeof(wrq));
    strncpy(wrq.ifr_name, wlan_interface, IFNAMSIZ);
    if (ioctl(sock, SIOCGIWSTATS, &wrq) < 0) {
        perror("ioctl");
        exit(EXIT_FAILURE);
    }

    // Calculate the wireless interface's signal strength in dBm
    int signal_strength = wrq.u.qual.level - 110;

    // Print the wireless interface's signal strength
    printf("Current Wi-Fi signal strength: %d dBm\n", signal_strength);

    // Close the wireless interface
    close(sock);

    // Exit the program
    exit(EXIT_SUCCESS);
}