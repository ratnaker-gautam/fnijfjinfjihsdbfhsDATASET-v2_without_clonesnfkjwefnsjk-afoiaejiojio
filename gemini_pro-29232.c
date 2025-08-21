//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <net/if_arp.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_INTERFACES 10

typedef struct {
    char *name;
    char *ip;
    char *mac;
} interface_info;

int main(int argc, char **argv) {
    int sock;
    struct ifreq ifreq[MAX_INTERFACES];
    interface_info interfaces[MAX_INTERFACES];
    int num_interfaces;
    int i;

    // Create a raw socket for communication
    sock = socket(AF_INET, SOCK_RAW, IPPROTO_RAW);
    if (sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Get a list of interfaces
    num_interfaces = 0;
    for (i = 0; i < MAX_INTERFACES; i++) {
        memset(&ifreq[i], 0, sizeof(struct ifreq));
        sprintf(ifreq[i].ifr_name, "wlan%d", i);
        if (ioctl(sock, SIOCGIFFLAGS, &ifreq[i]) >= 0) {
            if (ifreq[i].ifr_flags & IFF_UP) {
                interfaces[num_interfaces].name = strdup(ifreq[i].ifr_name);
                interfaces[num_interfaces].ip = strdup(inet_ntoa(((struct sockaddr_in *)&ifreq[i].ifr_addr)->sin_addr));
                interfaces[num_interfaces].mac = malloc(18);
                memset(interfaces[num_interfaces].mac, 0, 18);
                if (ioctl(sock, SIOCGIFHWADDR, &ifreq[i]) >= 0) {
                    sprintf(interfaces[num_interfaces].mac, "%02X:%02X:%02X:%02X:%02X:%02X",
                            (unsigned char)ifreq[i].ifr_hwaddr.sa_data[0],
                            (unsigned char)ifreq[i].ifr_hwaddr.sa_data[1],
                            (unsigned char)ifreq[i].ifr_hwaddr.sa_data[2],
                            (unsigned char)ifreq[i].ifr_hwaddr.sa_data[3],
                            (unsigned char)ifreq[i].ifr_hwaddr.sa_data[4],
                            (unsigned char)ifreq[i].ifr_hwaddr.sa_data[5]);
                }
                num_interfaces++;
            }
        }
    }

    // Print the information about the interfaces
    for (i = 0; i < num_interfaces; i++) {
        printf("Interface: %s\n", interfaces[i].name);
        printf("IP: %s\n", interfaces[i].ip);
        printf("MAC: %s\n", interfaces[i].mac);
        printf("\n");
    }

    // Free the memory allocated for the interfaces
    for (i = 0; i < num_interfaces; i++) {
        free(interfaces[i].name);
        free(interfaces[i].ip);
        free(interfaces[i].mac);
    }

    // Close the socket
    close(sock);

    return EXIT_SUCCESS;
}