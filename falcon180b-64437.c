//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <net/if.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/ioctl.h>
#include <linux/wireless.h>

#define MAX_LEN 1024
#define WIFI_DEVICE "wlan0"

void get_wifi_info() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    struct ifreq ifr;
    strcpy(ifr.ifr_name, WIFI_DEVICE);
    if (ioctl(sock, SIOCGIFHWADDR, &ifr) < 0) {
        perror("ioctl");
        exit(1);
    }
    close(sock);

    printf("MAC Address: ");
    for (int i = 0; i < 6; i++) {
        printf("%02X:", ifr.ifr_hwaddr.sa_data[i]);
    }
    printf("\n");

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in sin;
    memset(&sin, 0, sizeof(sin));
    sin.sin_family = AF_INET;
    sin.sin_port = htons(22);
    inet_pton(AF_INET, "192.168.1.1", &sin.sin_addr);
    if (connect(sock, (struct sockaddr *)&sin, sizeof(sin)) < 0) {
        perror("connect");
        exit(1);
    }

    char buffer[MAX_LEN];
    memset(buffer, 0, sizeof(buffer));
    while (recv(sock, buffer, MAX_LEN, 0) > 0) {
        printf("Received: %s", buffer);
    }

    close(sock);
}

int main() {
    get_wifi_info();

    return 0;
}