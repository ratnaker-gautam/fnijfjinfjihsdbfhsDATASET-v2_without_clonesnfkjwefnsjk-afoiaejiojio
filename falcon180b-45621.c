//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/wireless.h>

#define MAX_SSID_LEN 32
#define MAX_BSSID_LEN 18

struct wireless_info {
    char ifname[IFNAMSIZ];
    int freq;
    int signal;
    int noise;
    int quality;
    int level;
    int is_ap;
    char ssid[MAX_SSID_LEN];
    char bssid[MAX_BSSID_LEN];
};

int main() {
    int sock, i, ret, freq;
    struct iwreq wrq;
    struct wireless_info info[10];

    sock = socket(PF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    for (i = 0; i < 10; i++) {
        memset(&info[i], 0, sizeof(info[i]));
    }

    for (i = 0; i < 10; i++) {
        snprintf(info[i].ifname, IFNAMSIZ, "wlan%d", i);
        ret = ioctl(sock, SIOCGIWNAME, &info[i]);
        if (ret < 0) {
            perror("ioctl");
            exit(1);
        }

        if (info[i].is_ap) {
            printf("AP: %s\n", info[i].ssid);
        } else {
            printf("STA: %s\n", info[i].ssid);
        }
    }

    while (1) {
        for (i = 0; i < 10; i++) {
            ret = ioctl(sock, SIOCGIWSCAN, &info[i]);
            if (ret < 0) {
                perror("ioctl");
                exit(1);
            }

            if (info[i].is_ap) {
                printf("AP: %s\n", info[i].ssid);
            } else {
                printf("STA: %s\n", info[i].ssid);
            }
        }

        sleep(5);
    }

    close(sock);
    return 0;
}