//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define SMTP_PORT 25

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <host> <message>\n", argv[0]);
        return 1;
    }

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        fprintf(stderr, "inet_pton failed\n");
        return 1;
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return 1;
    }

    // Send the message
    char *message = argv[2];
    char buffer[BUF_SIZE];
    sprintf(buffer, "MAIL FROM: %s\r\n", argv[1]);
    send(sock, buffer, strlen(buffer), 0);
    sprintf(buffer, "RCPT TO: %s\r\n", argv[1]);
    send(sock, buffer, strlen(buffer), 0);
    sprintf(buffer, "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);
    sprintf(buffer, "%s\r\n", message);
    send(sock, buffer, strlen(buffer), 0);
    sprintf(buffer, ".\r\n");
    send(sock, buffer, strlen(buffer), 0);

    // Close the socket
    close(sock);

    return 0;
}