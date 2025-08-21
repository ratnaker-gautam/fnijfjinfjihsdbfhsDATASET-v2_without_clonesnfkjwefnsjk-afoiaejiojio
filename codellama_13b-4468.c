//Code Llama-13B DATASET v1.0 Category: Network Topology Mapper ; Style: ultraprecise
// C Network Topology Mapper
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_IP_ADDRESS 20
#define MAX_MAC_ADDRESS 20

struct ifaddrs *ifaddr, *ifa;
int family, s, n;
char ip_address[MAX_IP_ADDRESS], mac_address[MAX_MAC_ADDRESS];

int main() {
    // Get the current network interfaces
    if (getifaddrs(&ifaddr) == -1) {
        perror("getifaddrs");
        exit(EXIT_FAILURE);
    }

    // Iterate through the network interfaces
    for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next) {
        if (ifa->ifa_addr == NULL) {
            continue;
        }

        // Check if the interface is up and running
        if ((ifa->ifa_flags & IFF_UP) == 0) {
            continue;
        }

        // Get the interface family
        family = ifa->ifa_addr->sa_family;

        // Check if the interface is a network interface
        if (family == AF_INET || family == AF_INET6) {
            // Get the interface name
            printf("%s\n", ifa->ifa_name);

            // Get the interface IP address
            if (family == AF_INET) {
                s = socket(AF_INET, SOCK_DGRAM, 0);
                ioctl(s, SIOCGIFADDR, ifa->ifa_addr);
                inet_ntop(AF_INET, &((struct sockaddr_in *)ifa->ifa_addr)->sin_addr, ip_address, MAX_IP_ADDRESS);
                close(s);
            } else {
                s = socket(AF_INET6, SOCK_DGRAM, 0);
                ioctl(s, SIOCGIFADDR, ifa->ifa_addr);
                inet_ntop(AF_INET6, &((struct sockaddr_in6 *)ifa->ifa_addr)->sin6_addr, ip_address, MAX_IP_ADDRESS);
                close(s);
            }
            printf("IP: %s\n", ip_address);

            // Get the interface MAC address
            s = socket(AF_INET, SOCK_DGRAM, 0);
            ioctl(s, SIOCGIFHWADDR, ifa->ifa_addr);
            memcpy(mac_address, (char *) &((struct sockaddr_in *)ifa->ifa_addr)->sin_addr.s_addr, 6);
            close(s);
            printf("MAC: %s\n", mac_address);
        }
    }

    // Free the interface list
    freeifaddrs(ifaddr);

    return 0;
}