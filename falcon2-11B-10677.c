//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 143
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int socket_fd;
    struct sockaddr_in server;
    char buffer[BUF_SIZE];

    if (argc!= 2) {
        printf("Usage: %s <server-ip>\n", argv[0]);
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    if (inet_pton(AF_INET, argv[1], &server.sin_addr) <= 0) {
        printf("Invalid server IP address\n");
        return 1;
    }

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Failed to create socket");
        return 1;
    }

    if (connect(socket_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Failed to connect");
        return 1;
    }

    if (send(socket_fd, "CAPABILITY\r\n", sizeof("CAPABILITY\r\n"), 0) < 0) {
        perror("Failed to send CAPABILITY command");
        return 1;
    }

    if (recv(socket_fd, buffer, BUF_SIZE, 0) < 0) {
        perror("Failed to receive response");
        return 1;
    }

    printf("Server response: %s\n", buffer);

    close(socket_fd);

    return 0;
}