//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: happy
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
#define MAX_SSID_LEN 32

typedef struct {
    char ssid[MAX_SSID_LEN];
    int strength;
} wifi_info;

int main(int argc, char *argv[]) {
    int sock, i, n;
    struct ifreq ifr;
    char buf[BUF_SIZE];
    wifi_info *wifi_list = NULL;
    int num_wifi = 0;

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    strcpy(ifr.ifr_name, "wlan0");
    if (ioctl(sock, SIOCGIFNAME, &ifr) == -1) {
        printf("Error getting interface name\n");
        exit(1);
    }

    while (1) {
        memset(buf, 0, BUF_SIZE);
        n = read(sock, buf, BUF_SIZE);
        if (n <= 0) {
            printf("Error reading from socket\n");
            exit(1);
        }

        wifi_info *new_wifi = realloc(wifi_list, sizeof(wifi_info) * ++num_wifi);
        if (!new_wifi) {
            printf("Error allocating memory\n");
            exit(1);
        }
        wifi_list = new_wifi;

        char *pos = strstr(buf, "SSID:");
        if (pos) {
            pos += 5;
            int len = strlen(pos);
            if (len > MAX_SSID_LEN) {
                len = MAX_SSID_LEN;
            }
            strncpy(new_wifi->ssid, pos, len);
            new_wifi->ssid[len] = '\0';
        }

        pos = strstr(buf, "signal strength=");
        if (pos) {
            pos += 16;
            new_wifi->strength = atoi(pos);
        }
    }

    for (i = 0; i < num_wifi; i++) {
        printf("%s (%d)\n", wifi_list[i].ssid, wifi_list[i].strength);
    }

    close(sock);
    return 0;
}