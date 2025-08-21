//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <linux/if_arp.h>

int main() {
    struct ifreq ifr;
    int sockfd, i;
    char *iface = "wlan0";
    unsigned char *ptr;
    int ret;

    sockfd = socket(AF_PACKET, SOCK_DGRAM, htons(ETH_P_ALL));
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, iface, IFNAMSIZ);
    if (ioctl(sockfd, SIOCGIFHWADDR, &ifr) == -1) {
        perror("ioctl");
        return EXIT_FAILURE;
    }

    printf("Scanning for wireless networks on %s:\n", iface);

    char cmd[256];
    sprintf(cmd, "iwlist %s scanning", iface);
    FILE *fp = popen(cmd, "r");
    if (fp == NULL) {
        perror("popen");
        return EXIT_FAILURE;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, "Cell ") != NULL) {
            ptr = line;
            while (*ptr != ':')
                ptr++;
            ptr++;
            while (*ptr == ' ')
                ptr++;
            printf("BSSID: %02x:%02x:%02x:%02x:%02x:%02x\n", ptr[0], ptr[1], ptr[2], ptr[3], ptr[4], ptr[5]);
        } else if (strstr(line, "ESSID:") != NULL) {
            ptr = line;
            while (*ptr != '"')
                ptr++;
            ptr++;
            ret = 0;
            while (*ptr != '"') {
                printf("%c", *ptr);
                ret++;
                ptr++;
            }
            if (!ret)
                printf("N/A");
            printf("\n");
        } else if (strstr(line, "Signal level:") != NULL) {
            ptr = line;
            while (*ptr != ':')
                ptr++;
            ptr++;
            while (*ptr == ' ')
                ptr++;
            printf("Signal level: %s\n", ptr);
        }
    }

    pclose(fp);

    close(sockfd);

    return EXIT_SUCCESS;
}