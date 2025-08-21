//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <linux/wireless.h>

#define MAX_SCAN_RESULTS 10
#define MAX_SSID_LEN 64
#define MAX_BSSID_LEN 18

struct wireless_scan_result {
    char ssid[MAX_SSID_LEN];
    char bssid[MAX_BSSID_LEN];
    int signal_strength;
    int frequency;
};

int main(int argc, char *argv[]) {
    int sock, ret;
    struct iwreq wrq;
    struct wireless_scan_result results[MAX_SCAN_RESULTS];
    int num_results;

    sock = socket(PF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    strcpy(wrq.ifr_name, "wlan0");
    wrq.u.data.pointer = NULL;
    wrq.u.data.length = 0;
    ioctl(sock, SIOCGIWSCAN, &wrq);

    num_results = wrq.u.ap_addr.sa_data[2];
    if (num_results > MAX_SCAN_RESULTS) {
        num_results = MAX_SCAN_RESULTS;
    }

    for (int i = 0; i < num_results; i++) {
        memcpy(&results[i], &wrq.u.ap_addr.sa_data[3 + i * 24], sizeof(struct wireless_scan_result));
    }

    for (int i = 0; i < num_results; i++) {
        printf("%d. SSID: %s\n", i + 1, results[i].ssid);
        printf("  BSSID: %s\n", results[i].bssid);
        printf("  Signal strength: %d\n", results[i].signal_strength);
        printf("  Frequency: %d\n\n", results[i].frequency);
    }

    close(sock);
    return 0;
}