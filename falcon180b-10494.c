//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct addrinfo server_addr;
    char buffer[BUFFER_SIZE];

    if (argc!= 4) {
        fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.ai_family = AF_INET;
    server_addr.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(argv[1], "21", &server_addr, NULL)!= 0) {
        fprintf(stderr, "Error: Could not resolve server address\n");
        exit(1);
    }

    sockfd = socket(server_addr.ai_family, server_addr.ai_socktype, 0);
    if (sockfd == -1) {
        fprintf(stderr, "Error: Could not create socket\n");
        exit(1);
    }

    if (connect(sockfd, server_addr.ai_addr, server_addr.ai_addrlen) == -1) {
        fprintf(stderr, "Error: Could not connect to server\n");
        exit(1);
    }

    snprintf(buffer, BUFFER_SIZE, "USER %s\r\n", argv[2]);
    send(sockfd, buffer, strlen(buffer), 0);

    snprintf(buffer, BUFFER_SIZE, "PASS %s\r\n", argv[3]);
    send(sockfd, buffer, strlen(buffer), 0);

    while (1) {
        bzero(buffer, BUFFER_SIZE);
        int bytes_received = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            fprintf(stderr, "Error: Could not receive data from server\n");
            exit(1);
        }
        printf("%s", buffer);
    }

    close(sockfd);
    return 0;
}