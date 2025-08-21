//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <linux/wireless.h>

#define INTERFACE "wlan0"
#define SSID_LEN 32
#define MAX_AP_NUM 20
#define MAX_SSID_LEN 64

// struct for storing AP information
typedef struct {
    char ssid[MAX_SSID_LEN];
    int freq;
    int level;
} ap_info_t;

int main(int argc, char *argv[])
{
    int sock, i;
    struct ifreq ifr;
    struct iwreq wrq;
    char buf[4096];
    ap_info_t ap_info[MAX_AP_NUM];

    // open socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    // get interface index
    ifr.ifr_ifindex = if_nametoindex(INTERFACE);
    if (ifr.ifr_ifindex == 0) {
        printf("Error getting interface index\n");
        exit(1);
    }

    // set interface to monitor mode
    wrq.u.data.pointer = (caddr_t) "monitor";
    wrq.u.data.length = strlen("monitor");
    ioctl(sock, SIOCSIWMODE, &wrq);

    // get AP information
    for (i = 0; i < MAX_AP_NUM; i++) {
        memset(&wrq, 0, sizeof(wrq));
        wrq.u.data.pointer = (caddr_t) &ap_info[i];
        wrq.u.data.length = sizeof(ap_info_t);
        ioctl(sock, SIOCGIWAP, &wrq);
        if (ap_info[i].level > 0) {
            printf("AP %d: %s\n", i+1, ap_info[i].ssid);
        }
    }

    // close socket
    close(sock);

    return 0;
}