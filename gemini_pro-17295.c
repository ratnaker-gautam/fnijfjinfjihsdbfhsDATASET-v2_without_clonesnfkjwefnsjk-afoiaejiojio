//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <arpa/inet.h>

#define MAX_INTERFACES 10

struct interface_info {
    char name[IFNAMSIZ];
    unsigned int index;
    unsigned int flags;
    unsigned int mtu;
    struct sockaddr_in addr;
    struct sockaddr_in netmask;
    struct sockaddr_in broadcast;
};

int get_interface_info(struct interface_info *info, int index)
{
    int fd;
    struct ifreq ifr;

    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd == -1) {
        perror("socket");
        return -1;
    }

    ifr.ifr_ifindex = index;
    if (ioctl(fd, SIOCGIFNAME, &ifr) == -1) {
        perror("SIOCGIFNAME");
        close(fd);
        return -1;
    }
    strcpy(info->name, ifr.ifr_name);

    if (ioctl(fd, SIOCGIFINDEX, &ifr) == -1) {
        perror("SIOCGIFINDEX");
        close(fd);
        return -1;
    }
    info->index = ifr.ifr_ifindex;

    if (ioctl(fd, SIOCGIFFLAGS, &ifr) == -1) {
        perror("SIOCGIFFLAGS");
        close(fd);
        return -1;
    }
    info->flags = ifr.ifr_flags;

    if (ioctl(fd, SIOCGIFMTU, &ifr) == -1) {
        perror("SIOCGIFMTU");
        close(fd);
        return -1;
    }
    info->mtu = ifr.ifr_mtu;

    if (ioctl(fd, SIOCGIFADDR, &ifr) == -1) {
        perror("SIOCGIFADDR");
        close(fd);
        return -1;
    }
    memcpy(&info->addr, &ifr.ifr_addr, sizeof(struct sockaddr_in));

    if (ioctl(fd, SIOCGIFNETMASK, &ifr) == -1) {
        perror("SIOCGIFNETMASK");
        close(fd);
        return -1;
    }
    memcpy(&info->netmask, &ifr.ifr_netmask, sizeof(struct sockaddr_in));

    if (ioctl(fd, SIOCGIFBRDADDR, &ifr) == -1) {
        perror("SIOCGIFBRDADDR");
        close(fd);
        return -1;
    }
    memcpy(&info->broadcast, &ifr.ifr_broadaddr, sizeof(struct sockaddr_in));

    close(fd);

    return 0;
}

int main()
{
    struct interface_info interfaces[MAX_INTERFACES];
    int num_interfaces;
    int i;

    num_interfaces = 0;
    for (i = 1; i <= MAX_INTERFACES; i++) {
        if (get_interface_info(&interfaces[num_interfaces], i) == -1) {
            break;
        }
        num_interfaces++;
    }

    printf("Network Interface Information:\n");
    printf("-----------------------------\n");
    for (i = 0; i < num_interfaces; i++) {
        printf("Interface %d: %s\n", i + 1, interfaces[i].name);
        printf("  Index: %u\n", interfaces[i].index);
        printf("  Flags: 0x%08x\n", interfaces[i].flags);
        printf("  MTU: %u\n", interfaces[i].mtu);
        printf("  Address: %s\n", inet_ntoa(interfaces[i].addr.sin_addr));
        printf("  Netmask: %s\n", inet_ntoa(interfaces[i].netmask.sin_addr));
        printf("  Broadcast: %s\n", inet_ntoa(interfaces[i].broadcast.sin_addr));
        printf("\n");
    }

    return 0;
}