//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <net/if.h>
#include <arpa/inet.h>

#define MAX_INTERFACES 10

int main() {
    int sockfd;
    struct ifreq ifr[MAX_INTERFACES];
    struct sockaddr_in addr;

    // Create a socket for IPv4 communication
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // Get the list of network interfaces
    int numInterfaces = 0;
    for (int i = 0; i < MAX_INTERFACES; i++) {
        memset(&ifr[i], 0, sizeof(struct ifreq));
        snprintf(ifr[i].ifr_name, sizeof(ifr[i].ifr_name), "wlan%d", i);
        if (ioctl(sockfd, SIOCGIFFLAGS, &ifr[i]) < 0) {
            break;
        }
        if ((ifr[i].ifr_flags & IFF_UP) && (ifr[i].ifr_flags & IFF_RUNNING)) {
            numInterfaces++;
        }
    }

    // Display the list of network interfaces
    printf("Network Interfaces:\n");
    for (int i = 0; i < numInterfaces; i++) {
        printf("%s\n", ifr[i].ifr_name);

        // Get the IP address of the network interface
        ioctl(sockfd, SIOCGIFADDR, &ifr[i]);
        memcpy(&addr, &ifr[i].ifr_addr, sizeof(struct sockaddr_in));
        printf("IP Address: %s\n", inet_ntoa(addr.sin_addr));

        // Get the subnet mask of the network interface
        ioctl(sockfd, SIOCGIFNETMASK, &ifr[i]);
        memcpy(&addr, &ifr[i].ifr_netmask, sizeof(struct sockaddr_in));
        printf("Subnet Mask: %s\n", inet_ntoa(addr.sin_addr));

        // Get the broadcast address of the network interface
        ioctl(sockfd, SIOCGIFBRDADDR, &ifr[i]);
        memcpy(&addr, &ifr[i].ifr_broadaddr, sizeof(struct sockaddr_in));
        printf("Broadcast Address: %s\n", inet_ntoa(addr.sin_addr));

        // Get the MAC address of the network interface
        ioctl(sockfd, SIOCGIFHWADDR, &ifr[i]);
        printf("MAC Address: ");
        for (int j = 0; j < 6; j++) {
            printf("%02x:", ifr[i].ifr_hwaddr.sa_data[j]);
        }
        printf("\n");
    }

    // Close the socket
    close(sockfd);

    return 0;
}