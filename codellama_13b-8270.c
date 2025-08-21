//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: paranoid
// paranoid_socket.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sock;
    struct sockaddr_in addr;
    char buffer[1024];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket()");
        exit(1);
    }

    // Initialize address structure
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect()");
        exit(1);
    }

    // Send data
    char *message = "GET / HTTP/1.1\r\n\r\n";
    if (send(sock, message, strlen(message), 0) < 0) {
        perror("send()");
        exit(1);
    }

    // Receive data
    int bytes_received = 0;
    while ((bytes_received = recv(sock, buffer, 1024, 0)) > 0) {
        printf("%s", buffer);
    }

    // Close socket
    close(sock);

    return 0;
}