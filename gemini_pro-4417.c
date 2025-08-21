//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(110);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    // Send the USER command
    char buf[1024];
    sprintf(buf, "USER username\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(1);
    }

    // Check if the server's response is OK
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        exit(1);
    }

    // Send the PASS command
    sprintf(buf, "PASS password\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(1);
    }

    // Check if the server's response is OK
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        exit(1);
    }

    // Send the LIST command
    sprintf(buf, "LIST\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    while (recv(sockfd, buf, sizeof(buf), 0) > 0) {
        printf("%s", buf);
    }

    // Close the socket
    close(sockfd);

    return 0;
}