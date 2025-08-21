//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/wireless.h>

#define MAX_SSID_LENGTH 32

struct wireless_dev {
    char ifname[IFNAMSIZ];
    int id;
    int freq;
    int signal;
    int noise;
    int quality;
    int encryption;
    char ssid[MAX_SSID_LENGTH];
};

int get_wireless_devs(struct wireless_dev *devs, int max_devs) {
    int i = 0;
    int sock = socket(PF_INET, SOCK_DGRAM, 0);

    if (sock == -1) {
        perror("socket");
        return -1;
    }

    struct ifreq ifr;
    strcpy(ifr.ifr_name, "wlan0");
    if (ioctl(sock, SIOCGIFINDEX, &ifr) == -1) {
        perror("ioctl");
        return -1;
    }

    struct iwreq wrq;
    memset(&wrq, 0, sizeof(wrq));
    wrq.u.data.pointer = devs;
    wrq.u.data.length = max_devs * sizeof(struct wireless_dev);

    if (ioctl(sock, SIOCGIWSCAN, &wrq) == -1) {
        perror("ioctl");
        return -1;
    }

    close(sock);

    return i;
}

int main() {
    struct wireless_dev devs[10];
    int num_devs = get_wireless_devs(devs, 10);

    for (int i = 0; i < num_devs; i++) {
        printf("Interface: %s\n", devs[i].ifname);
        printf("ID: %d\n", devs[i].id);
        printf("Frequency: %d\n", devs[i].freq);
        printf("Signal: %d\n", devs[i].signal);
        printf("Noise: %d\n", devs[i].noise);
        printf("Quality: %d\n", devs[i].quality);
        printf("Encryption: %d\n", devs[i].encryption);
        printf("SSID: %s\n", devs[i].ssid);
        printf("\n");
    }

    return 0;
}