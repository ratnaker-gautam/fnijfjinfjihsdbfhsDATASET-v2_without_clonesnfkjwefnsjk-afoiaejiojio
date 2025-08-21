//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <linux/wireless.h>

int main()
{
    int sock;
    struct iwreq wrq;
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }
    strcpy(wrq.ifr_name, "wlan0");
    if (ioctl(sock, SIOCGIWESSID, &wrq) < 0) {
        perror("ioctl");
        close(sock);
        return EXIT_FAILURE;
    }
    printf("SSID: %s\n", wrq.u.essid.pointer);
    if (ioctl(sock, SIOCGIWENCODE, &wrq) < 0) {
        perror("ioctl");
        close(sock);
        return EXIT_FAILURE;
    }
    if (wrq.u.encoding.flags & IW_ENCODE_DISABLED)
        printf("Encryption: disabled\n");
    else if (wrq.u.encoding.flags & IW_ENCODE_OPEN)
        printf("Encryption: open\n");
    else if (wrq.u.encoding.flags & IW_ENCODE_RESTRICTED)
        printf("Encryption: restricted\n");
    else
        printf("Encryption: unknown\n");
    if (ioctl(sock, SIOCGIWAP, &wrq) < 0) {
        perror("ioctl");
        close(sock);
        return EXIT_FAILURE;
    }
    printf("MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
           (unsigned char)wrq.u.ap_addr.sa_data[0],
           (unsigned char)wrq.u.ap_addr.sa_data[1],
           (unsigned char)wrq.u.ap_addr.sa_data[2],
           (unsigned char)wrq.u.ap_addr.sa_data[3],
           (unsigned char)wrq.u.ap_addr.sa_data[4],
           (unsigned char)wrq.u.ap_addr.sa_data[5]);
    if (ioctl(sock, SIOCGIWMODE, &wrq) < 0) {
        perror("ioctl");
        close(sock);
        return EXIT_FAILURE;
    }
    switch (wrq.u.mode) {
        case IW_MODE_AUTO:
            printf("Mode: auto\n");
            break;
        case IW_MODE_ADHOC:
            printf("Mode: ad-hoc\n");
            break;
        case IW_MODE_INFRA:
            printf("Mode: infrastructure\n");
            break;
        default:
            printf("Mode: unknown\n");
            break;
    }
    if (ioctl(sock, SIOCGIWSTATS, &wrq) < 0) {
        perror("ioctl");
        close(sock);
        return EXIT_FAILURE;
    }
    printf("Link quality: %d%%\n", wrq.u.qual.qual);
    printf("Signal level: %d dBm\n", wrq.u.qual.level);
    printf("Noise level: %d dBm\n", wrq.u.qual.noise);
    close(sock);
    return EXIT_SUCCESS;
}