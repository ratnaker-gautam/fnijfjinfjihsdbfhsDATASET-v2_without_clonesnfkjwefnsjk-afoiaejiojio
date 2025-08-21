//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <net/ethernet.h>
#include <netinet/in.h>
#include <signal.h>

#define MAX_INTERFACES 16

struct interface {
    char name[IFNAMSIZ];
    char mac[ETH_ALEN];
    int ip;
};

struct interface interfaces[MAX_INTERFACES];
int num_interfaces;

void signal_handler(int signum) {
    printf("\nCaught signal %d, exiting...\n", signum);
    exit(0);
}

int main(int argc, char *argv[]) {
    int sock, err;
    struct ifconf ifc;
    struct ifreq ifr;
    struct sockaddr_in *sin;

    // Register signal handler to catch Ctrl-C
    signal(SIGINT, signal_handler);

    // Create a socket to get interface information
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Get the list of network interfaces
    ifc.ifc_len = sizeof(interfaces);
    ifc.ifc_buf = (caddr_t)interfaces;
    err = ioctl(sock, SIOCGIFCONF, &ifc);
    if (err < 0) {
        perror("ioctl");
        exit(1);
    }

    // Parse the list of interfaces
    num_interfaces = ifc.ifc_len / sizeof(struct interface);
    for (int i = 0; i < num_interfaces; i++) {
        // Get the interface name
        strncpy(ifr.ifr_name, interfaces[i].name, IFNAMSIZ);

        // Get the MAC address
        err = ioctl(sock, SIOCGIFHWADDR, &ifr);
        if (err < 0) {
            perror("ioctl");
            exit(1);
        }
        memcpy(interfaces[i].mac, ifr.ifr_hwaddr.sa_data, ETH_ALEN);

        // Get the IP address
        sin = (struct sockaddr_in *)&ifr.ifr_addr;
        interfaces[i].ip = sin->sin_addr.s_addr;
    }

    // Close the socket
    close(sock);

    // Print the list of interfaces
    printf("My network interfaces:\n");
    for (int i = 0; i < num_interfaces; i++) {
        printf("  %s:\n", interfaces[i].name);
        printf("    MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
               interfaces[i].mac[0], interfaces[i].mac[1], interfaces[i].mac[2],
               interfaces[i].mac[3], interfaces[i].mac[4], interfaces[i].mac[5]);
        printf("    IP: %s\n", inet_ntoa(interfaces[i].ip));
    }

    return 0;
}