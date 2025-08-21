//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_HOPS 30
#define MAX_HOSTS 1024

struct host_info {
    char ip_addr[16];
    int hops;
    int status;
};

struct host_info hosts[MAX_HOSTS];
int num_hosts = 0;

void print_usage() {
    printf("Usage: ntm <IP address> <num hops>\n");
    printf("Example: ntm 192.168.1.1 3\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage();
        return 1;
    }

    char *ip_addr = argv[1];
    int num_hops = atoi(argv[2]);

    if (num_hops < 1 || num_hops > MAX_HOPS) {
        printf("Invalid number of hops\n");
        return 1;
    }

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Set socket options
    int ttl = num_hops + 1;
    if (setsockopt(sockfd, IPPROTO_IP, IP_TTL, &ttl, sizeof(ttl)) == -1) {
        perror("setsockopt");
        return 1;
    }

    // Send a ping to the specified IP address
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip_addr);
    addr.sin_port = htons(0);

    int len = sizeof(addr);
    if (sendto(sockfd, NULL, 0, 0, (struct sockaddr *) &addr, len) == -1) {
        perror("sendto");
        return 1;
    }

    // Receive ICMP packets
    fd_set readfds;
    struct timeval timeout;
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;

    while (1) {
        FD_ZERO(&readfds);
        FD_SET(sockfd, &readfds);

        int ret = select(sockfd + 1, &readfds, NULL, NULL, &timeout);
        if (ret == -1) {
            perror("select");
            return 1;
        }

        if (FD_ISSET(sockfd, &readfds)) {
            char buf[1024];
            int len = sizeof(addr);
            if (recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *) &addr, &len) == -1) {
                perror("recvfrom");
                return 1;
            }

            // Check if the received packet is an ICMP echo reply
            if (buf[0] == 0 && buf[1] == 0 && buf[2] == 0 && buf[3] == 0) {
                // Get the source IP address of the ICMP packet
                char src_ip_addr[16];
                inet_ntop(AF_INET, &addr.sin_addr, src_ip_addr, sizeof(src_ip_addr));

                // Check if the IP address is already in the list of hosts
                int found = 0;
                for (int i = 0; i < num_hosts; i++) {
                    if (strcmp(hosts[i].ip_addr, src_ip_addr) == 0) {
                        found = 1;
                        break;
                    }
                }

                // If the IP address is not in the list of hosts, add it
                if (!found) {
                    strcpy(hosts[num_hosts].ip_addr, src_ip_addr);
                    hosts[num_hosts].hops = num_hops;
                    hosts[num_hosts].status = 1;
                    num_hosts++;
                }
            }
        } else {
            break;
        }
    }

    // Close the socket
    close(sockfd);

    // Print the list of hosts
    printf("IP Address\tHops\tStatus\n");
    for (int i = 0; i < num_hosts; i++) {
        printf("%s\t%d\t%s\n", hosts[i].ip_addr, hosts[i].hops, hosts[i].status ? "Alive" : "Dead");
    }

    return 0;
}