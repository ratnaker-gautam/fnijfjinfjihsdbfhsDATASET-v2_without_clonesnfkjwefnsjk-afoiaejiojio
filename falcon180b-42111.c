//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {
    int sock;
    struct ifreq ifr;
    char buf[1024];
    int len;
    struct sockaddr_in *sin;

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    strcpy(ifr.ifr_name, "wlan0");
    if (ioctl(sock, SIOCGIFHWADDR, &ifr) == -1) {
        perror("ioctl");
        exit(1);
    }

    strcpy(ifr.ifr_name, "wlan0");
    if (ioctl(sock, SIOCGIFINDEX, &ifr) == -1) {
        perror("ioctl");
        exit(1);
    }

    sin = (struct sockaddr_in *)&ifr.ifr_addr;
    sin->sin_family = AF_INET;
    sin->sin_port = htons(9);

    while (1) {
        len = recvfrom(sock, buf, sizeof(buf), 0, NULL, NULL);
        if (len <= 0) {
            continue;
        }

        printf("Received packet: %s\n", buf);
    }

    close(sock);
    return 0;
}