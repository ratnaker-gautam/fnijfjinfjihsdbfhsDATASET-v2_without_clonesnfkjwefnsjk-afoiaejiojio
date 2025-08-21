//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 21

int main() {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char *host = "127.0.0.1";
    char buffer[4096];

    // Create socket
    sockfd = socket(PF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set server address
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, host, &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Receive welcome message
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }
    printf("%s", buffer);

    // Send login command
    strcpy(buffer, "USER username\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n == -1) {
        perror("send");
        exit(1);
    }

    // Receive login response
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }
    printf("%s", buffer);

    // Send password command
    strcpy(buffer, "PASS password\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n == -1) {
        perror("send");
        exit(1);
    }

    // Receive password response
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }
    printf("%s", buffer);

    // Send list command
    strcpy(buffer, "LIST\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n == -1) {
        perror("send");
        exit(1);
    }

    // Receive list response
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }
    printf("%s", buffer);

    // Close socket
    close(sockfd);

    return 0;
}