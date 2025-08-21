//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/ioctl.h>

#define BUF_SIZE 1024
#define MAX_DEVICES 32

struct device {
    char name[IF_NAMESIZE];
    int index;
};

void print_devices(struct device *devices, int num_devices) {
    printf("Available wireless devices:\n");
    for (int i = 0; i < num_devices; i++) {
        printf("%s (%d)\n", devices[i].name, devices[i].index);
    }
}

int main() {
    struct device devices[MAX_DEVICES];
    int num_devices = 0;
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock == -1) {
        printf("Error opening socket\n");
        return 1;
    }

    char buf[BUF_SIZE];
    struct ifreq ifr;
    strcpy(ifr.ifr_name, "wlan0");
    ioctl(sock, SIOCGIFINDEX, &ifr);
    int index = ifr.ifr_ifindex;

    while (num_devices < MAX_DEVICES) {
        strcpy(ifr.ifr_name, "wlan");
        sprintf(ifr.ifr_name + 4, "%d", num_devices + 1);
        ioctl(sock, SIOCGIFINDEX, &ifr);
        if (ifr.ifr_ifindex!= 0) {
            strcpy(devices[num_devices].name, ifr.ifr_name);
            devices[num_devices].index = ifr.ifr_ifindex;
            num_devices++;
        }
    }

    print_devices(devices, num_devices);

    close(sock);
    return 0;
}