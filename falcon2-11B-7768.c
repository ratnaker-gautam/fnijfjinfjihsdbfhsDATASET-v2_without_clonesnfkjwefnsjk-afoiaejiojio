//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_IP "192.168.0.1"
#define PORT 1234
#define MAX_PACKET_SIZE 1000

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;

    if (argc!= 2) {
        printf("Usage: %s <host>", argv[0]);
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect to server failed");
        exit(EXIT_FAILURE);
    }

    char packet[MAX_PACKET_SIZE];
    memset(packet, 0, MAX_PACKET_SIZE);
    snprintf(packet, MAX_PACKET_SIZE, "Hello from client!\n");

    n = write(sockfd, packet, strlen(packet));
    if (n < 0) {
        perror("write to socket failed");
        exit(EXIT_FAILURE);
    }

    char response[MAX_PACKET_SIZE];
    memset(response, 0, MAX_PACKET_SIZE);
    n = read(sockfd, response, MAX_PACKET_SIZE);
    if (n < 0) {
        perror("read from socket failed");
        exit(EXIT_FAILURE);
    }

    printf("Response from server: %s\n", response);

    close(sockfd);
    return 0;
}