//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_INTERFACES 64
#define BUF_SIZE 1024

typedef struct interface {
    int index;
    char name[IFNAMSIZ];
    char ip_addr[INET_ADDRSTRLEN];
    char mac_addr[18];
    int mtu;
    int up;
} interface_t;

int main() {
    int sockfd;
    struct ifreq ifr;
    interface_t interfaces[MAX_INTERFACES];
    int num_interfaces = 0;

    // Create a raw socket
    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_RAW);
    if (sockfd == -1) {
        perror("socket()");
        return -1;
    }

    // Get a list of all network interfaces
    for (int i = 0; i < MAX_INTERFACES; i++) {
        memset(&ifr, 0, sizeof(struct ifreq));
        snprintf(ifr.ifr_name, IFNAMSIZ, "eth%d", i);

        // Get the interface index
        if (ioctl(sockfd, SIOCGIFINDEX, &ifr) == -1) {
            perror("ioctl(SIOCGIFINDEX)");
            continue;
        }

        // Skip interfaces that are not up
        if (ioctl(sockfd, SIOCGIFFLAGS, &ifr) == -1) {
            perror("ioctl(SIOCGIFFLAGS)");
            continue;
        }
        if (!(ifr.ifr_flags & IFF_UP)) {
            continue;
        }

        // Get the interface IP address
        if (ioctl(sockfd, SIOCGIFADDR, &ifr) == -1) {
            perror("ioctl(SIOCGIFADDR)");
            continue;
        }
        struct sockaddr_in *addr = (struct sockaddr_in *) &ifr.ifr_addr;
        inet_ntop(AF_INET, &addr->sin_addr, interfaces[num_interfaces].ip_addr, INET_ADDRSTRLEN);

        // Get the interface MAC address
        if (ioctl(sockfd, SIOCGIFHWADDR, &ifr) == -1) {
            perror("ioctl(SIOCGIFHWADDR)");
            continue;
        }
        memcpy(interfaces[num_interfaces].mac_addr, ifr.ifr_hwaddr.sa_data, 6);
        sprintf(interfaces[num_interfaces].mac_addr + 12, "%02x:%02x",
                ifr.ifr_hwaddr.sa_data[6], ifr.ifr_hwaddr.sa_data[7]);

        // Get the interface MTU
        if (ioctl(sockfd, SIOCGIFMTU, &ifr) == -1) {
            perror("ioctl(SIOCGIFMTU)");
            continue;
        }
        interfaces[num_interfaces].mtu = ifr.ifr_mtu;

        // Save the interface information
        interfaces[num_interfaces].index = i;
        strcpy(interfaces[num_interfaces].name, ifr.ifr_name);
        interfaces[num_interfaces].up = 1;

        num_interfaces++;
    }

    // Close the raw socket
    close(sockfd);

    // Print the network topology
    printf("Network Topology:\n");
    for (int i = 0; i < num_interfaces; i++) {
        printf("Interface: %s\n", interfaces[i].name);
        printf("  IP Address: %s\n", interfaces[i].ip_addr);
        printf("  MAC Address: %s\n", interfaces[i].mac_addr);
        printf("  MTU: %d\n", interfaces[i].mtu);
        printf("  Up: %s\n", interfaces[i].up ? "Yes" : "No");
        printf("\n");
    }

    return 0;
}