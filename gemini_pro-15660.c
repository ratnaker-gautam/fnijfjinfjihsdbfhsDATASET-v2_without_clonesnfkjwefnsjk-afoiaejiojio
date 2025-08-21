//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <net/if.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <linux/wireless.h>

#define MAX_INTERFACES 10

int main()
{
    int sockfd, ret;
    struct iwreq wrq;
    int i, len;
    char essid[33];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    for (i = 0; i < MAX_INTERFACES; i++) {
        strncpy(wrq.ifr_name, "wlan0", IFNAMSIZ);
        ret = ioctl(sockfd, SIOCGIWESSID, &wrq);
        if (ret < 0) {
            perror("ioctl");
            close(sockfd);
            return -1;
        }

        len = wrq.u.essid.length;
        strncpy(essid, wrq.u.essid.pointer, len);
        essid[len] = '\0';

        printf("ESSID: %s\n", essid);

        wrq.u.data.pointer = malloc(IFNAMSIZ + sizeof(struct iw_quality));
        wrq.u.data.flags = 0;
        ret = ioctl(sockfd, SIOCGIWTHRSPY, &wrq);
        if (ret < 0) {
            perror("ioctl");
            free(wrq.u.data.pointer);
            close(sockfd);
            return -1;
        }

        struct iw_quality *qual = (struct iw_quality *)wrq.u.data.pointer;
        printf("Signal Level: %d dBm\n", qual->level);
        printf("Signal Noise: %d dBm\n", qual->noise);
        printf("Signal Quality: %d%%\n", qual->qual);

        free(wrq.u.data.pointer);
    }

    close(sockfd);
    return 0;
}