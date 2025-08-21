//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define SERVER_PORT 110
#define BUFFER_SIZE 1024

void main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char hostname[20] = "localhost";
    char username[20] = "user";
    char password[20] = "pass";
    char buffer[BUFFER_SIZE];
    int bytes_received;
    int bytes_sent;
    int status;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    status = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (status == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    sprintf(buffer, "USER %s\r\n", username);
    bytes_sent = send(sockfd, buffer, strlen(buffer), 0);
    if (bytes_sent == -1) {
        printf("Error sending USER command\n");
        exit(1);
    }

    bytes_received = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        printf("Error receiving server response\n");
        exit(1);
    }

    printf("Server response: %s\n", buffer);

    sprintf(buffer, "PASS %s\r\n", password);
    bytes_sent = send(sockfd, buffer, strlen(buffer), 0);
    if (bytes_sent == -1) {
        printf("Error sending PASS command\n");
        exit(1);
    }

    bytes_received = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        printf("Error receiving server response\n");
        exit(1);
    }

    printf("Server response: %s\n", buffer);

    close(sockfd);
}