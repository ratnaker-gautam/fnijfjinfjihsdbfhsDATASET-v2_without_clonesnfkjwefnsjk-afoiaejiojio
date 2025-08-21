//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <net/if.h>
#include <sys/ioctl.h>

#define BUF_SIZE 1024
#define MAX_DEVICES 10

struct device {
    char name[IF_NAMESIZE];
    char mac[18];
};

void scan_devices(void) {
    struct ifreq ifr;
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    strcpy(ifr.ifr_name, "wlan0");
    ioctl(sock, SIOCGIFHWADDR, &ifr);

    printf("Scanning devices...\n");

    for (int i = 0; i < MAX_DEVICES; i++) {
        strcpy(ifr.ifr_name, "wlan0mon");
        ioctl(sock, SIOCGIFFLAGS, &ifr);

        if (ifr.ifr_flags & IFF_UP) {
            strcpy(ifr.ifr_name, "wlan0mon");
            ioctl(sock, SIOCGIFHWADDR, &ifr);

            printf("Device %d:\n", i+1);
            printf("Name: %s\n", ifr.ifr_name);
            printf("MAC Address: %02X:%02X:%02X:%02X:%02X:%02X\n\n", ifr.ifr_hwaddr.sa_data[0], ifr.ifr_hwaddr.sa_data[1], ifr.ifr_hwaddr.sa_data[2], ifr.ifr_hwaddr.sa_data[3], ifr.ifr_hwaddr.sa_data[4], ifr.ifr_hwaddr.sa_data[5]);
        }
    }

    close(sock);
}

int main(void) {
    scan_devices();
    return 0;
}