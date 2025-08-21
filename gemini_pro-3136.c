//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include <net/if.h>
#include <net/ethernet.h>
#include <linux/sockios.h>
#include <linux/wireless.h>

#define MAX_INTERFACES 10
#define MAX_SSID_LEN 32
#define MAX_SIGNAL_LEN 32

int main(int argc, char **argv) {
    int s, i, j;
    struct ifreq ifr[MAX_INTERFACES];
    char buf[1024];
    struct iwreq *iwr;
    int found = 0;

    // Get a socket
    if ((s = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        return -1;
    }

    // Get a list of interfaces
    if (ioctl(s, SIOCGIFCONF, &ifr) < 0) {
        perror("ioctl(SIOCGIFCONF)");
        close(s);
        return -1;
    }

    // Iterate over the interfaces
    for (i = 0; i < MAX_INTERFACES && ifr[i].ifr_name[0] != '\0'; i++) {
        // Check if the interface is up
        if (ioctl(s, SIOCGIFFLAGS, &ifr[i]) < 0) {
            perror("ioctl(SIOCGIFFLAGS)");
            continue;
        }

        if (!(ifr[i].ifr_flags & IFF_UP)) {
            continue;
        }

        // Check if the interface is a wireless interface
        if (ioctl(s, SIOCGIWNAME, &ifr[i]) < 0) {
            perror("ioctl(SIOCGIWNAME)");
            continue;
        }

        if (strcmp(ifr[i].ifr_name, "lo") == 0) {
            continue;
        }

        found = 1;

        // Get the ESSID of the interface
        iwr = (struct iwreq *)&buf;
        memset(iwr, 0, sizeof(*iwr));
        strncpy(iwr->ifr_name, ifr[i].ifr_name, IFNAMSIZ);
        iwr->u.essid.pointer = (caddr_t)&buf[sizeof(*iwr)];
        iwr->u.essid.length = MAX_SSID_LEN;
        if (ioctl(s, SIOCGIWESSID, iwr) < 0) {
            perror("ioctl(SIOCGIWESSID)");
            continue;
        }

        // Get the signal strength of the interface
        iwr = (struct iwreq *)&buf;
        memset(iwr, 0, sizeof(*iwr));
        strncpy(iwr->ifr_name, ifr[i].ifr_name, IFNAMSIZ);
        iwr->u.power.flags = 0;
        if (ioctl(s, SIOCGIWPOWER, iwr) < 0) {
            perror("ioctl(SIOCGIWPOWER)");
            continue;
        }

        // Print the interface information
        printf(
            "%s: %s (%d dBm)\n",
            ifr[i].ifr_name,
            iwr->u.essid.pointer,
            iwr->u.power.value
        );
    }

    if (!found) {
        printf("No wireless interfaces found\n");
    }

    close(s);
    return 0;
}