//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int sockfd, bytes;
    struct sockaddr_in server, client;
    char buffer[1024];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    bzero(&server, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(argv[1]);
    server.sin_port = htons(5000);

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    while (1) {
        bzero(buffer, sizeof(buffer));
        bytes = recv(sockfd, buffer, sizeof(buffer), 0);
        if (bytes <= 0) {
            perror("recv");
            break;
        }

        printf("Received packet: %s\n", buffer);

        bzero(buffer, sizeof(buffer));
        bytes = send(sockfd, buffer, sizeof(buffer), 0);
        if (bytes <= 0) {
            perror("send");
            break;
        }

        printf("Sent packet: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}