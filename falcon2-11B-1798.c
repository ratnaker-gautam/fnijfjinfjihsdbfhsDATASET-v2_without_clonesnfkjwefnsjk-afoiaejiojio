//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <sys/wait.h>
#include <errno.h>
#include <signal.h>
#include <time.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_IP);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the firewall rules
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // HTTP port
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    char packet[1024];
    int packet_size;

    // Block incoming connections
    while (1) {
        packet_size = recvfrom(sockfd, packet, sizeof(packet), 0, NULL, NULL);
        if (packet_size > 0) {
            struct iphdr *ip = (struct iphdr *)packet;
            if (ip->protocol == IPPROTO_ICMP) {
                struct icmphdr *icmp = (struct icmphdr *)((char *)ip + sizeof(struct iphdr));
                if (icmp->type == ICMP_ECHOREPLY && icmp->code == 0) {
                    // Allow ping response
                    sendto(sockfd, packet, packet_size, 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
                }
            }
        }
    }

    return 0;
}