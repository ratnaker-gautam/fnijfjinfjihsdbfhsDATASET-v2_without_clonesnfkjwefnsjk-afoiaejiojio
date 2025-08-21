//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <arpa/inet.h>

#define MAX_INTERFACES 10

typedef struct {
    char name[IFNAMSIZ];
    struct sockaddr_in address;
    struct sockaddr_in netmask;
    struct sockaddr_in gateway;
} interface_info;

int main() {
    int sockfd;
    struct ifreq ifr;
    interface_info interfaces[MAX_INTERFACES];
    int num_interfaces = 0;

    // Open a socket to use for the network interface queries.
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Iterate over the network interfaces and gather information about each one.
    for (int i = 0; i < MAX_INTERFACES; i++) {
        memset(&ifr, 0, sizeof(ifr));
        snprintf(ifr.ifr_name, IFNAMSIZ, "eth%d", i);

        // Get the interface's IP address.
        if (ioctl(sockfd, SIOCGIFADDR, &ifr) < 0) {
            perror("ioctl");
            continue;
        }
        memcpy(&interfaces[num_interfaces].address, &ifr.ifr_addr, sizeof(ifr.ifr_addr));

        // Get the interface's netmask.
        if (ioctl(sockfd, SIOCGIFNETMASK, &ifr) < 0) {
            perror("ioctl");
            continue;
        }
        memcpy(&interfaces[num_interfaces].netmask, &ifr.ifr_addr, sizeof(ifr.ifr_addr));

        // Get the interface's gateway.
        if (ioctl(sockfd, SIOCGIFBRDADDR, &ifr) < 0) {
            perror("ioctl");
            continue;
        }
        memcpy(&interfaces[num_interfaces].gateway, &ifr.ifr_addr, sizeof(ifr.ifr_addr));

        // Increment the number of interfaces found.
        num_interfaces++;
    }

    // Close the socket.
    close(sockfd);

    // Print out a summary of the network topology.
    printf("Network Topology:\n");
    printf("-----------------\n");
    printf("Interface  IP Address     Netmask       Gateway\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < num_interfaces; i++) {
        char ip_address[INET_ADDRSTRLEN];
        char netmask[INET_ADDRSTRLEN];
        char gateway[INET_ADDRSTRLEN];

        inet_ntop(AF_INET, &interfaces[i].address, ip_address, INET_ADDRSTRLEN);
        inet_ntop(AF_INET, &interfaces[i].netmask, netmask, INET_ADDRSTRLEN);
        inet_ntop(AF_INET, &interfaces[i].gateway, gateway, INET_ADDRSTRLEN);

        printf("%-10s  %-15s  %-15s  %-15s\n", interfaces[i].name, ip_address, netmask, gateway);
    }

    return EXIT_SUCCESS;
}