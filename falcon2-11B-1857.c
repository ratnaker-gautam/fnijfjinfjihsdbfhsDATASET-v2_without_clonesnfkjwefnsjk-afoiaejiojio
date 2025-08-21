//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: paranoid
#include <stdio.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>

int main() {
    int sockfd;
    struct sockaddr_in addr;
    struct sockaddr_in sender;
    socklen_t addrlen = sizeof(sender);

    // Open a socket
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the interface address and port
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(12345);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Start listening for packets
    while (1) {
        struct sockaddr_in recv_addr;
        socklen_t recv_addr_len = sizeof(recv_addr);
        char buffer[1024];

        // Receive a packet
        if (recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&recv_addr, &recv_addr_len) < 0) {
            perror("recvfrom");
            exit(1);
        }

        // Print out the packet information
        printf("Received packet from %s:%d\n", inet_ntoa(recv_addr.sin_addr), ntohs(recv_addr.sin_port));

        // Print out the sender address and port
        if (recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&sender, &addrlen) < 0) {
            perror("recvfrom");
            exit(1);
        }
        printf("Sent packet to %s:%d\n", inet_ntoa(sender.sin_addr), ntohs(sender.sin_port));
    }

    close(sockfd);
    return 0;
}