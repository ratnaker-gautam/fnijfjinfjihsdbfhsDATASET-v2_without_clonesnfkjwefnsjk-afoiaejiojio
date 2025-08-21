//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: Claude Shannon
#include <stdio.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    char buffer[100];

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation error");
        exit(1);
    }

    portno = 12345; // Replace with your desired port number

    memset((char *)&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("inet_pton() error");
        exit(1);
    }

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind() error");
        exit(1);
    }

    while (1) {
        memset(buffer, '0', sizeof(buffer));
        int bytes_recv = recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);

        if (bytes_recv <= 0) {
            perror("recvfrom() error");
            exit(1);
        }

        printf("Received data: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}