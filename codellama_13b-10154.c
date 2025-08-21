//Code Llama-13B DATASET v1.0 Category: Building a IMAP Client ; Style: excited
// Building a IMAP Client in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 143
#define BUF_SIZE 1024

int main() {
    int sock, n;
    char buf[BUF_SIZE];
    struct sockaddr_in server;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Initialize the server address
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect failed");
        exit(1);
    }

    // Send a greeting to the server
    n = send(sock, "HELO client\r\n", 11, 0);
    if (n < 0) {
        perror("send failed");
        exit(1);
    }

    // Receive the server's response
    n = recv(sock, buf, BUF_SIZE, 0);
    if (n < 0) {
        perror("recv failed");
        exit(1);
    }
    printf("Received %d bytes from the server\n", n);

    // Send a command to the server
    n = send(sock, "LIST\r\n", 6, 0);
    if (n < 0) {
        perror("send failed");
        exit(1);
    }

    // Receive the server's response
    n = recv(sock, buf, BUF_SIZE, 0);
    if (n < 0) {
        perror("recv failed");
        exit(1);
    }
    printf("Received %d bytes from the server\n", n);

    // Close the socket
    close(sock);

    return 0;
}