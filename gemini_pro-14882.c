//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <linux/wireless.h>

#define MAX_ESSID_LEN 32

int main()
{
    // Create a socket for the Wi-Fi interface
    int sock = socket(PF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Get the interface name
    char interface[IFNAMSIZ];
    strcpy(interface, "wlan0"); // Replace with the appropriate interface name

    // Perform an SIOCGIWESSID ioctl to get the ESSID
    struct iwreq wrq;
    memset(&wrq, 0, sizeof(wrq));
    strcpy(wrq.ifr_name, interface);
    if (ioctl(sock, SIOCGIWESSID, &wrq) < 0) {
        perror("ioctl(SIOCGIWESSID)");
        close(sock);
        return EXIT_FAILURE;
    }

    // Print the ESSID
    printf("Connected to: %s\n", wrq.u.essid.pointer);

    // Perform an SIOCGIWSTATS ioctl to get the signal strength
    struct iwreq wrq_stats;
    memset(&wrq_stats, 0, sizeof(wrq_stats));
    strcpy(wrq_stats.ifr_name, interface);
    if (ioctl(sock, SIOCGIWSTATS, &wrq_stats) < 0) {
        perror("ioctl(SIOCGIWSTATS)");
        close(sock);
        return EXIT_FAILURE;
    }

    // Calculate the signal strength in dBm
    int signal_strength = wrq_stats.u.qual.level;

    // Print the signal strength
    printf("Signal strength: %d dBm\n", signal_strength);

    // Close the socket
    close(sock);

    return EXIT_SUCCESS;
}