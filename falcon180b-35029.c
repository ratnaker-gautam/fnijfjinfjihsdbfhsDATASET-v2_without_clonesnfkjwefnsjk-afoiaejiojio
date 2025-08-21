//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/wireless.h>

#define MAX_STR_LEN 100

struct wifi_dev {
    char ifname[IFNAMSIZ];
    int sock;
};

int wifi_init(struct wifi_dev *dev, const char *ifname) {
    dev->sock = socket(PF_INET, SOCK_DGRAM, 0);
    if (dev->sock == -1) {
        perror("socket");
        return -1;
    }

    strncpy(dev->ifname, ifname, IFNAMSIZ);

    return 0;
}

int wifi_close(struct wifi_dev *dev) {
    close(dev->sock);
    return 0;
}

int wifi_get_signal_strength(struct wifi_dev *dev, int *strength) {
    struct iwreq wrq;
    struct iw_range range;

    memset(&wrq, 0, sizeof(wrq));
    memset(&range, 0, sizeof(range));

    strncpy(wrq.ifr_name, dev->ifname, IFNAMSIZ);
    wrq.u.data.pointer = &range;
    wrq.u.data.length = sizeof(range);

    if (ioctl(dev->sock, SIOCGIWSCAN, &wrq) == -1) {
        perror("ioctl");
        return -1;
    }

    *strength = range.max_qual.level;

    return 0;
}

int main() {
    struct wifi_dev dev;
    int strength;

    if (wifi_init(&dev, "wlan0") == -1) {
        return -1;
    }

    while (1) {
        if (wifi_get_signal_strength(&dev, &strength) == -1) {
            perror("ioctl");
            break;
        }

        printf("Signal strength: %d\n", strength);
        usleep(500000);
    }

    wifi_close(&dev);

    return 0;
}