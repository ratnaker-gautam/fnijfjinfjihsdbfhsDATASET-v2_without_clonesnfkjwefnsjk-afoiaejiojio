//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>

#define MAX_SSID_LENGTH 32
#define MAX_BSSID_LENGTH 18

struct bss_info {
    char ssid[MAX_SSID_LENGTH];
    char bssid[MAX_BSSID_LENGTH];
    int signal_strength;
};

void print_bss_info(struct bss_info *bss_info) {
    printf("SSID: %s\n", bss_info->ssid);
    printf("BSSID: %s\n", bss_info->bssid);
    printf("Signal Strength: %d\n\n", bss_info->signal_strength);
}

int main(int argc, char *argv[]) {
    int sock, res;
    struct sockaddr_in si_other;
    socklen_t slen = sizeof(si_other);
    char buffer[1024];
    char *token;
    struct bss_info bss_info;

    if (argc!= 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_IP);
    if (sock == -1) {
        printf("Error: Failed to create socket\n");
        return 1;
    }

    strcpy(bss_info.ssid, "");
    strcpy(bss_info.bssid, "");
    bss_info.signal_strength = 0;

    while (1) {
        res = recvfrom(sock, buffer, sizeof(buffer), 0, (struct sockaddr *)&si_other, &slen);
        if (res <= 0) {
            continue;
        }

        token = strtok(buffer, "\n");
        while (token!= NULL) {
            if (strstr(token, "SSID")!= NULL) {
                strcpy(bss_info.ssid, strtok(NULL, " "));
            } else if (strstr(token, "BSSID")!= NULL) {
                strcpy(bss_info.bssid, strtok(NULL, " "));
            } else if (strstr(token, "Signal level")!= NULL) {
                bss_info.signal_strength = atoi(strtok(NULL, " "));
            }

            token = strtok(NULL, "\n");
        }

        print_bss_info(&bss_info);
    }

    close(sock);
    return 0;
}