//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUF_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buffer[BUF_SIZE];
    char recv_buffer[BUF_SIZE];
    int n;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(110);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    // Send USER command
    sprintf(send_buffer, "USER %s\r\n", getlogin());
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    // Send PASS command
    sprintf(send_buffer, "PASS %s\r\n", "password");
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    // Send LIST command
    sprintf(send_buffer, "LIST\r\n");
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    // Receive server response
    n = recv(sockfd, recv_buffer, BUF_SIZE, 0);
    if (n <= 0) {
        printf("Error receiving server response\n");
        return 1;
    }

    // Print server response
    printf("Server response:\n%s", recv_buffer);

    // Close socket
    close(sockfd);

    return 0;
}