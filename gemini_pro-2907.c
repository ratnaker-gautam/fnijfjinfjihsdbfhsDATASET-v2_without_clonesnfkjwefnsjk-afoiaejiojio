//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include <net/if.h>
#include <linux/wireless.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUF_SIZE 16

int main() {
    int sockfd, ret;
    char buf[BUF_SIZE];
    struct iwreq wrq;

    // Open a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket()");
        return -1;
    }

    // Set the interface name
    strncpy(wrq.ifr_name, "wlan0", IFNAMSIZ);

    // Get the signal strength
    wrq.u.data.pointer = buf;
    wrq.u.data.length = sizeof(buf);
    wrq.u.data.flags = 1;  // Set the request type to "get"
    ret = ioctl(sockfd, SIOCGIWESSID, &wrq);
    if (ret < 0) {
        perror("ioctl(SIOCGIWESSID)");
        close(sockfd);
        return -1;
    }

    // Parse the signal strength from the buffer
    int signal_strength = (int)buf[3];

    // Print the signal strength
    printf("Signal strength: %d dBm\n", signal_strength);

    // Close the socket
    close(sockfd);

    return 0;
}