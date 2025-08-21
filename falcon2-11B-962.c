//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 21
#define BUF_SIZE 1024

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Connect to server
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        exit(1);
    }

    // Send command
    char command[BUF_SIZE];
    sprintf(command, "USER anonymous\r\n");
    send(sockfd, command, strlen(command), 0);

    // Receive response
    char response[BUF_SIZE];
    recv(sockfd, response, BUF_SIZE, 0);
    printf("%s\n", response);

    // Send password
    sprintf(command, "PASS secret\r\n");
    send(sockfd, command, strlen(command), 0);

    // Receive response
    recv(sockfd, response, BUF_SIZE, 0);
    printf("%s\n", response);

    // Send command
    sprintf(command, "LIST\r\n");
    send(sockfd, command, strlen(command), 0);

    // Receive response
    recv(sockfd, response, BUF_SIZE, 0);
    printf("%s\n", response);

    // Close socket
    close(sockfd);

    return 0;
}