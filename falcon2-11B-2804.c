//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PACKET_SIZE 512
#define MAX_SOCKETS 10

int main() {
    int sockfd, numSockets;
    struct sockaddr_in serverAddr, clientAddr;
    char packet[MAX_PACKET_SIZE];
    int n;

    numSockets = 1;
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset((char *)&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(80);
    if (inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr) <= 0) {
        perror("inet_pton failed");
        exit(EXIT_FAILURE);
    }

    if ((bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr))) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    memset((char *)&clientAddr, 0, sizeof(clientAddr));
    clientAddr.sin_family = AF_INET;
    clientAddr.sin_port = htons(0);
    clientAddr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *)&clientAddr, sizeof(clientAddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    while (numSockets > 0) {
        if ((sockfd = accept(sockfd, (struct sockaddr *)&clientAddr, (socklen_t*)&n)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Client connected: %s:%d\n", inet_ntoa(clientAddr.sin_addr), ntohs(clientAddr.sin_port));

        while ((n = recvfrom(sockfd, packet, MAX_PACKET_SIZE, 0, (struct sockaddr *)&clientAddr, (socklen_t*)&n)) > 0) {
            printf("Received data from client: %s\n", packet);
        }

        if (sendto(sockfd, "PONG!", strlen("PONG!"), 0, (struct sockaddr *)&clientAddr, n) < 0) {
            perror("sendto failed");
            exit(EXIT_FAILURE);
        }

        close(sockfd);
        numSockets--;
    }

    exit(EXIT_SUCCESS);
}