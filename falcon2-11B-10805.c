//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 110
#define MAX_LINE 1024
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int socket_fd, port_no, n;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE], line[MAX_LINE];

    // Create socket
    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    printf("Connected to POP3 server\n");

    // Authenticate to server
    printf("Enter username: ");
    fgets(line, sizeof(line), stdin);
    strncpy(buffer, line, sizeof(buffer));
    n = strlen(buffer);
    if (n > 0) {
        buffer[n-1] = '\0';
    }

    printf("Enter password: ");
    fgets(line, sizeof(line), stdin);
    strncpy(buffer+n, line, sizeof(buffer)-n);
    n = strlen(buffer+n);
    if (n > 0) {
        buffer[n-1] = '\0';
    }

    if (send(socket_fd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        exit(1);
    }

    printf("Authenticated successfully\n");

    // Check for unread messages
    if (send(socket_fd, "STAT\r\n", 7, 0) < 0) {
        perror("send");
        exit(1);
    }

    if (recv(socket_fd, buffer, BUFFER_SIZE, 0) < 0) {
        perror("recv");
        exit(1);
    }

    printf("%s\n", buffer);

    // Download unread messages
    while (1) {
        if (send(socket_fd, "RETR 1\r\n", 11, 0) < 0) {
            perror("send");
            exit(1);
        }

        if (recv(socket_fd, buffer, BUFFER_SIZE, 0) < 0) {
            perror("recv");
            exit(1);
        }

        printf("%s\n", buffer);
    }

    close(socket_fd);
    return 0;
}