//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    int opt = 1;
    char *hostname = "localhost";
    int portno = 8080;
    char buffer[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(portno);
    inet_pton(AF_INET, hostname, &servaddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Error connecting to server\n");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server\n");

    while (1) {
        memset(buffer, 0, BUF_SIZE);
        if (recv(sockfd, buffer, BUF_SIZE, 0) < 0) {
            printf("Error receiving data\n");
            exit(EXIT_FAILURE);
        }
        printf("%s", buffer);
    }

    close(sockfd);
    return 0;
}