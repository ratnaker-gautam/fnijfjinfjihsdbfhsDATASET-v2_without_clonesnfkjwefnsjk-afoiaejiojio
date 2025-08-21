//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <arpa/inet.h>

#define MAX_INTERFACES 100
#define MAX_NAME_LEN 16
#define MAX_ADDR_LEN 32

struct if_info {
    char name[MAX_NAME_LEN];
    char addr[MAX_ADDR_LEN];
    unsigned int flags;
};

int main() {
    int sock, n, i;
    struct if_info interfaces[MAX_INTERFACES];
    struct ifreq ifr;

    sock = socket(PF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    ifr.ifr_addr.sa_family = AF_INET;

    for (i = 0; i < MAX_INTERFACES; i++) {
        sprintf(ifr.ifr_name, "eth%d", i);
        if (ioctl(sock, SIOCGIFFLAGS, &ifr) < 0) {
            perror("ioctl");
            continue;
        }

        if (!(ifr.ifr_flags & IFF_UP)) {
            continue;
        }

        strcpy(interfaces[n].name, ifr.ifr_name);

        if (ioctl(sock, SIOCGIFADDR, &ifr) < 0) {
            perror("ioctl");
            continue;
        }

        inet_ntop(AF_INET, &((struct sockaddr_in *)&ifr.ifr_addr)->sin_addr, interfaces[n].addr, MAX_ADDR_LEN);

        n++;
    }

    close(sock);

    printf("Network Interfaces:\n");
    for (i = 0; i < n; i++) {
        printf("  %s: %s\n", interfaces[i].name, interfaces[i].addr);
    }

    return EXIT_SUCCESS;
}