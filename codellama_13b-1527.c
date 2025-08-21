//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: invasive
// SMTP client example program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define MAX_BUF_SIZE 1024

int main(int argc, char **argv) {
    // Check command line arguments
    if (argc != 3) {
        printf("Usage: %s <server> <message>\n", argv[0]);
        return 1;
    }

    // Set up socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Set up server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    if (server_addr.sin_addr.s_addr == INADDR_NONE) {
        printf("Invalid server address\n");
        return 1;
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Send HELO command
    char cmd[MAX_BUF_SIZE];
    sprintf(cmd, "HELO %s\r\n", argv[1]);
    if (send(sock, cmd, strlen(cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send MAIL FROM command
    sprintf(cmd, "MAIL FROM:<%s>\r\n", argv[1]);
    if (send(sock, cmd, strlen(cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send RCPT TO command
    sprintf(cmd, "RCPT TO:<%s>\r\n", argv[2]);
    if (send(sock, cmd, strlen(cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send DATA command
    sprintf(cmd, "DATA\r\n");
    if (send(sock, cmd, strlen(cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send message
    sprintf(cmd, "%s\r\n", argv[2]);
    if (send(sock, cmd, strlen(cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send QUIT command
    sprintf(cmd, "QUIT\r\n");
    if (send(sock, cmd, strlen(cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Close socket
    close(sock);

    return 0;
}