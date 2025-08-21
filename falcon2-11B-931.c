//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 110

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    int n;
    char buffer[1024];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error opening socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("localhost");
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting");
        exit(1);
    }

    if ((newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &n)) < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    printf("Connected to POP3 server.\n");

    while (1) {
        bzero(buffer, 1024);
        if (recv(newsockfd, buffer, 1024, 0) < 0) {
            perror("Error reading from socket");
            exit(1);
        }

        printf("Received message: %s\n", buffer);
        if (strcmp(buffer, "QUIT") == 0) {
            break;
        }

        if (send(newsockfd, "OK\r\n", 4, 0) < 0) {
            perror("Error writing to socket");
            exit(1);
        }
    }

    close(newsockfd);
    close(sockfd);
    return 0;
}