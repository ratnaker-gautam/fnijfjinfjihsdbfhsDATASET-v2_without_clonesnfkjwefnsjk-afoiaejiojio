//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_INTERFACES 16

typedef struct
{
    char name[IFNAMSIZ];
    unsigned int index;
    unsigned int flags;
    char mac[6];
} network_interface_t;

int main(int argc, char **argv)
{
    int sockfd;
    struct ifreq ifr[MAX_INTERFACES];
    network_interface_t interfaces[MAX_INTERFACES];
    int num_interfaces = 0;
    int i;

    // Open a socket to get the network interface information
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Get the list of network interfaces
    for (i = 0; i < MAX_INTERFACES; i++)
    {
        ifr[i].ifr_ifrn.ifrn_name[0] = '\0';
        if (ioctl(sockfd, SIOCGIFNAME, &ifr[i]) == -1)
        {
            break;
        }
        num_interfaces++;
    }

    // Get the details of each network interface
    for (i = 0; i < num_interfaces; i++)
    {
        strcpy(interfaces[i].name, ifr[i].ifr_ifrn.ifrn_name);
        interfaces[i].index = ifr[i].ifr_ifru.ifru_ivalue;
        interfaces[i].flags = ifr[i].ifr_flags;

        if (ioctl(sockfd, SIOCGIFHWADDR, &ifr[i]) == -1)
        {
            perror("ioctl SIOCGIFHWADDR");
            return EXIT_FAILURE;
        }
        memcpy(interfaces[i].mac, ifr[i].ifr_hwaddr.sa_data, 6);
    }

    // Print the details of each network interface
    printf("Network Interfaces:\n");
    for (i = 0; i < num_interfaces; i++)
    {
        printf("Name: %s\n", interfaces[i].name);
        printf("Index: %u\n", interfaces[i].index);
        printf("Flags: 0x%08x\n", interfaces[i].flags);
        printf("MAC Address: %02x:%02x:%02x:%02x:%02x:%02x\n",
               interfaces[i].mac[0], interfaces[i].mac[1],
               interfaces[i].mac[2], interfaces[i].mac[3],
               interfaces[i].mac[4], interfaces[i].mac[5]);
        printf("\n");
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}