//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <netdb.h>
#include <ifaddrs.h>
#include <sys/types.h>
#include <sys/socket.h>

#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_INTERFACES 20
#define MAX_ADDRESSES 100

struct network_interface {
    char name[32];
    char ip_addresses[MAX_ADDRESSES][INET6_ADDRSTRLEN];
    int num_ip_addresses;
};

struct network_scanner {
    struct network_interface interfaces[MAX_INTERFACES];
    int num_interfaces;
};

int main() {
    struct network_scanner scanner;
    scanner.num_interfaces = 0;

    struct ifaddrs *addrs, *addr;

    if (getifaddrs(&addrs) != 0) {
        perror("getifaddrs");
        return EXIT_FAILURE;
    }

    for (addr = addrs; addr != NULL; addr = addr->ifa_next) {
        if (addr->ifa_addr == NULL || addr->ifa_addr->sa_family != AF_INET) {
            continue;
        }

        struct sockaddr_in *addr_in = (struct sockaddr_in *)addr->ifa_addr;
        char ip_address[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &addr_in->sin_addr, ip_address, INET_ADDRSTRLEN);

        int found = 0;
        for (int i = 0; i < scanner.num_interfaces; i++) {
            if (strcmp(scanner.interfaces[i].name, addr->ifa_name) == 0) {
                strcpy(scanner.interfaces[i].ip_addresses[scanner.interfaces[i].num_ip_addresses], ip_address);
                scanner.interfaces[i].num_ip_addresses++;
                found = 1;
                break;
            }
        }

        if (!found) {
            strcpy(scanner.interfaces[scanner.num_interfaces].name, addr->ifa_name);
            strcpy(scanner.interfaces[scanner.num_interfaces].ip_addresses[0], ip_address);
            scanner.interfaces[scanner.num_interfaces].num_ip_addresses = 1;
            scanner.num_interfaces++;
        }
    }

    freeifaddrs(addrs);

    for (int i = 0; i < scanner.num_interfaces; i++) {
        printf("Interface: %s\n", scanner.interfaces[i].name);
        for (int j = 0; j < scanner.interfaces[i].num_ip_addresses; j++) {
            printf("  IP Address: %s\n", scanner.interfaces[i].ip_addresses[j]);
        }
    }

    return EXIT_SUCCESS;
}