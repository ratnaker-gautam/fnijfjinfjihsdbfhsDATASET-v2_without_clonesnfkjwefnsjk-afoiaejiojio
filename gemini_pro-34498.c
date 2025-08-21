//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netpacket/packet.h>
#include <net/ethernet.h>

#define MAX_INTERFACES 10

int main()
{
    int sock, err;
    struct ifreq ifr[MAX_INTERFACES];
    struct sockaddr_ll sll;
    unsigned char buf[4096];
    int i, j;

    sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sock == -1) {
        perror("socket");
        return -1;
    }

    for (i = 0; i < MAX_INTERFACES; i++) {
        memset(&ifr[i], 0, sizeof(struct ifreq));
        snprintf(ifr[i].ifr_name, sizeof(ifr[i].ifr_name), "eth%d", i);
        err = ioctl(sock, SIOCGIFFLAGS, &ifr[i]);
        if (err == -1) {
            perror("ioctl");
            continue;
        }
        if (!(ifr[i].ifr_flags & IFF_UP)) {
            continue;
        }
        err = ioctl(sock, SIOCGIFHWADDR, &ifr[i]);
        if (err == -1) {
            perror("ioctl");
            continue;
        }
    }

    while (1) {
        memset(&sll, 0, sizeof(struct sockaddr_ll));
        sll.sll_family = AF_PACKET;
        sll.sll_protocol = htons(ETH_P_ALL);
        sll.sll_ifindex = ifr[0].ifr_ifindex;
        sll.sll_halen = ETH_ALEN;
        memset(sll.sll_addr, 0xff, ETH_ALEN);

        err = bind(sock, (struct sockaddr *) &sll, sizeof(struct sockaddr_ll));
        if (err == -1) {
            perror("bind");
            continue;
        }

        memset(buf, 0, sizeof(buf));
        err = recvfrom(sock, buf, sizeof(buf), 0, NULL, NULL);
        if (err == -1) {
            perror("recvfrom");
            continue;
        }

        printf("Received packet from ");
        for (j = 0; j < ETH_ALEN; j++) {
            printf("%02x", buf[j]);
            if (j < ETH_ALEN - 1) {
                printf(":");
            }
        }
        printf("\n");
    }

    close(sock);

    return 0;
}