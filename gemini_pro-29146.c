//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/wireless.h>

int main(int argc, char *argv[]) {
    int fd, ret;
    char dev[IFNAMSIZ] = "wlp3s0";
    struct iwreq req;

    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    strncpy(req.ifr_name, dev, IFNAMSIZ);
    ret = ioctl(fd, SIOCGIWESSID, &req);
    if (ret == -1) {
        perror("ioctl");
        return EXIT_FAILURE;
    }

    printf("ESSID: %s\n", req.u.essid.pointer);

    ret = ioctl(fd, SIOCGIWAP, &req);
    if (ret == -1) {
        perror("ioctl");
        return EXIT_FAILURE;
    }

    printf("MAC: %02x:%02x:%02x:%02x:%02x:%02x\n", req.u.ap_addr.sa_data[0],
            req.u.ap_addr.sa_data[1], req.u.ap_addr.sa_data[2],
            req.u.ap_addr.sa_data[3], req.u.ap_addr.sa_data[4],
            req.u.ap_addr.sa_data[5]);

    ret = ioctl(fd, SIOCGIWSENS, &req);
    if (ret == -1) {
        perror("ioctl");
        return EXIT_FAILURE;
    }

    printf("Signal strength: %d\n", req.u.sens.value);

    close(fd);
    return EXIT_SUCCESS;
}