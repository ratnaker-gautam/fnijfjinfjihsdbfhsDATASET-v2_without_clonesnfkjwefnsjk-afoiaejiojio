//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <net/if.h>

#define BUF_SIZE 1024
#define MAX_SSID_LEN 32
#define MAX_BSSID_LEN 18

struct bss_info {
    char bssid[MAX_BSSID_LEN];
    char ssid[MAX_SSID_LEN];
    int channel;
    int rssi;
};

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct ifreq ifr;
    strcpy(ifr.ifr_name, "wlan0");
    if (ioctl(sock, SIOCGIFHWADDR, &ifr) < 0) {
        printf("Error getting MAC address\n");
        exit(1);
    }

    char mac_addr[18];
    sprintf(mac_addr, "%02X:%02X:%02X:%02X:%02X:%02X", ifr.ifr_hwaddr.sa_data[0],
            ifr.ifr_hwaddr.sa_data[1], ifr.ifr_hwaddr.sa_data[2], ifr.ifr_hwaddr.sa_data[3],
            ifr.ifr_hwaddr.sa_data[4], ifr.ifr_hwaddr.sa_data[5]);

    struct sockaddr_in si_other;
    struct sockaddr_in si_me;
    memset(&si_other, 0, sizeof(si_other));
    memset(&si_me, 0, sizeof(si_me));

    si_other.sin_family = AF_INET;
    si_other.sin_port = htons(0x8888);
    inet_pton(AF_INET, "255.255.255.255", &si_other.sin_addr);

    si_me.sin_family = AF_INET;
    si_me.sin_port = htons(0x8888);
    inet_pton(AF_INET, "192.168.1.100", &si_me.sin_addr);

    char buf[BUF_SIZE];
    while (1) {
        memset(buf, 0, BUF_SIZE);
        if (recvfrom(sock, buf, BUF_SIZE, 0, NULL, NULL) < 0) {
            printf("Error receiving packet\n");
            exit(1);
        }

        struct bss_info *bss_info = (struct bss_info *) buf;
        printf("SSID: %s\n", bss_info->ssid);
        printf("BSSID: %s\n", bss_info->bssid);
        printf("Channel: %d\n", bss_info->channel);
        printf("RSSI: %d\n", bss_info->rssi);
        printf("\n");
    }

    close(sock);
    return 0;
}