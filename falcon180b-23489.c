//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <errno.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_DEVICES 10

struct device {
    char name[IFNAMSIZ];
    int index;
    bool is_up;
};

int main() {
    struct device devices[MAX_DEVICES];
    int num_devices = 0;

    printf("Scanning for wireless networks...\n");

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    struct ifreq ifr;
    char buf[1024];

    memset(&ifr, 0, sizeof(ifr));

    while (ioctl(sock, SIOCGIFINDEX, &ifr)!= -1) {
        if (ifr.ifr_ifindex >= 0 && ifr.ifr_ifindex < MAX_DEVICES) {
            strncpy(devices[ifr.ifr_ifindex].name, ifr.ifr_name, IFNAMSIZ);
            devices[ifr.ifr_ifindex].index = ifr.ifr_ifindex;

            int s = socket(AF_INET, SOCK_DGRAM, 0);
            if (s!= -1) {
                struct ifreq ifr2;
                strcpy(ifr2.ifr_name, devices[ifr.ifr_ifindex].name);
                ifr2.ifr_ifindex = ifr.ifr_ifindex;

                if (ioctl(s, SIOCGIFFLAGS, &ifr2)!= -1) {
                    if (ifr2.ifr_flags & IFF_UP) {
                        devices[ifr.ifr_ifindex].is_up = true;
                    }
                }

                close(s);
            }
        }

        num_devices++;
    }

    printf("Found %d devices:\n", num_devices);

    for (int i = 0; i < num_devices; i++) {
        if (devices[i].is_up) {
            printf("%s (%d)\n", devices[i].name, devices[i].index);
        }
    }

    close(sock);
    return 0;
}