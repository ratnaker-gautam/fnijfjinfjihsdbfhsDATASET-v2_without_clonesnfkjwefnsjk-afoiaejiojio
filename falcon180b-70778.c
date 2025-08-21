//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];
    char command[BUF_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: Could not create socket\n");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Could not connect to server\n");
        exit(1);
    }

    // Send USER command
    strcpy(command, "USER anonymous\r\n");
    send(sockfd, command, strlen(command), 0);

    // Receive server response
    memset(buffer, 0, BUF_SIZE);
    recv(sockfd, buffer, BUF_SIZE, 0);
    printf("Server response: %s", buffer);

    // Send PASS command
    strcpy(command, "PASS anonymous\r\n");
    send(sockfd, command, strlen(command), 0);

    // Receive server response
    memset(buffer, 0, BUF_SIZE);
    recv(sockfd, buffer, BUF_SIZE, 0);
    printf("Server response: %s", buffer);

    // Send command to list directory contents
    strcpy(command, "LIST\r\n");
    send(sockfd, command, strlen(command), 0);

    // Receive directory contents
    memset(buffer, 0, BUF_SIZE);
    while (recv(sockfd, buffer, BUF_SIZE, 0) > 0) {
        printf("%s", buffer);
    }

    // Close socket
    close(sockfd);

    return 0;
}