//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <net/ethernet.h>
#include <ifaddrs.h>

struct ifaddrs *addr_list;
int main(int argc, char *argv[]) {
    // Check if program is run with root privileges
    if (geteuid()!= 0) {
        printf("This program must be run as root.\n");
        exit(1);
    }
    
    // Get list of all network interfaces
    if (getifaddrs(&addr_list) == -1) {
        perror("getifaddrs");
        exit(1);
    }
    
    // Print out the interface name, IP address, and MAC address
    for (struct ifaddrs *ifa = addr_list; ifa!= NULL; ifa = ifa->ifa_next) {
        if (ifa->ifa_addr == NULL)
            continue;
        char iface[128], ip[INET6_ADDRSTRLEN];
        struct sockaddr *sa = (struct sockaddr *)ifa->ifa_addr;
        if (sa->sa_family == AF_INET) {
            inet_ntop(AF_INET, &(((struct sockaddr_in *)sa)->sin_addr), ip, sizeof(ip));
        } else if (sa->sa_family == AF_INET6) {
            inet_ntop(AF_INET6, &(((struct sockaddr_in6 *)sa)->sin6_addr), ip, sizeof(ip));
        }
        if (ifa->ifa_flags & IFF_UP)
            printf("%s (%s) is up\n", ifa->ifa_name, ip);
        else
            printf("%s (%s) is down\n", ifa->ifa_name, ip);
        printf("  MAC Address: %02x:%02x:%02x:%02x:%02x:%02x\n",
            iface[0], iface[1], iface[2],
            iface[3], iface[4], iface[5]);
        memset(iface, 0, sizeof(iface));
    }
    freeifaddrs(addr_list);
    return 0;
}