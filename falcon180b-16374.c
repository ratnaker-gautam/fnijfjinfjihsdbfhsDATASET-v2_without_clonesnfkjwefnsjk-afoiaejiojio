//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX_DATA_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, n, len, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_DATA_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(serv_addr.sin_zero, 8);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    serv_addr.sin_port = htons(SERVER_PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server\n");

    while (1) {
        memset(buffer, 0, MAX_DATA_SIZE);
        if ((n = read(sockfd, buffer, MAX_DATA_SIZE)) <= 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        printf("Received data from server: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}