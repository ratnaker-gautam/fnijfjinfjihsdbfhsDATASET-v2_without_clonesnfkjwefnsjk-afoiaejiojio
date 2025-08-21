//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define MAX_INTERFACES 16

struct interface_info {
    char name[IFNAMSIZ];
    unsigned int index;
    unsigned int flags;
    unsigned int mtu;
    struct sockaddr_in addr;
    struct sockaddr_in mask;
    struct sockaddr_in bcast;
};

int main() {
    int sockfd;
    struct ifreq ifr;
    struct interface_info interfaces[MAX_INTERFACES];
    int num_interfaces = 0;

    // Create a raw socket to get network interface information.
    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_RAW);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Get a list of all network interfaces.
    for (int i = 0; i < MAX_INTERFACES; i++) {
        memset(&ifr, 0, sizeof(ifr));
        snprintf(ifr.ifr_name, IFNAMSIZ, "eth%d", i);
        if (ioctl(sockfd, SIOCGIFFLAGS, &ifr) == -1) {
            break;
        }

        // Save the interface information.
        strcpy(interfaces[num_interfaces].name, ifr.ifr_name);
        interfaces[num_interfaces].index = ifr.ifr_ifindex;
        interfaces[num_interfaces].flags = ifr.ifr_flags;

        // Get the interface's IP address, netmask, and broadcast address.
        if (ioctl(sockfd, SIOCGIFADDR, &ifr) == -1) {
            perror("ioctl");
            exit(1);
        }
        memcpy(&interfaces[num_interfaces].addr, &ifr.ifr_addr, sizeof(ifr.ifr_addr));

        if (ioctl(sockfd, SIOCGIFNETMASK, &ifr) == -1) {
            perror("ioctl");
            exit(1);
        }
        memcpy(&interfaces[num_interfaces].mask, &ifr.ifr_addr, sizeof(ifr.ifr_addr));

        if (ioctl(sockfd, SIOCGIFBRDADDR, &ifr) == -1) {
            perror("ioctl");
            exit(1);
        }
        memcpy(&interfaces[num_interfaces].bcast, &ifr.ifr_addr, sizeof(ifr.ifr_addr));

        num_interfaces++;
    }

    close(sockfd);

    // Print the network topology.
    printf("Network Topology:\n");
    for (int i = 0; i < num_interfaces; i++) {
        printf("  %s (index %d):\n", interfaces[i].name, interfaces[i].index);
        printf("    flags: 0x%08x\n", interfaces[i].flags);
        printf("    MTU: %u\n", interfaces[i].mtu);
        printf("    IP address: %s\n", inet_ntoa(interfaces[i].addr.sin_addr));
        printf("    Netmask: %s\n", inet_ntoa(interfaces[i].mask.sin_addr));
        printf("    Broadcast address: %s\n", inet_ntoa(interfaces[i].bcast.sin_addr));
    }

    return 0;
}