//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>

#include <net/if.h>
#include <net/ethernet.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_INTERFACES 10

int main()
{
    struct ifreq ifr[MAX_INTERFACES];
    int sockfd, num_interfaces;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    num_interfaces = 0;
    for (int i = 0; i < MAX_INTERFACES; i++) {
        snprintf(ifr[i].ifr_name, IFNAMSIZ, "wlan%d", i);
        if (ioctl(sockfd, SIOCGIFFLAGS, &ifr[i]) == -1) {
            break;
        }
        if (!(ifr[i].ifr_flags & IFF_UP)) {
            continue;
        }
        num_interfaces++;
    }

    if (num_interfaces == 0) {
        printf("No wireless interfaces found.\n");
        return EXIT_FAILURE;
    }

    printf("Found %d wireless interfaces:\n", num_interfaces);
    for (int i = 0; i < num_interfaces; i++) {
        printf("  %s\n", ifr[i].ifr_name);
    }

    close(sockfd);
    return EXIT_SUCCESS;
}