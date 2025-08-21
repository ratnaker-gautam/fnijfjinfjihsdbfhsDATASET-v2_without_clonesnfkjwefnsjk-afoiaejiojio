//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 1024

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect() failed");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server
    char *msg = "Hello, world!";
    if (send(sock, msg, strlen(msg), 0) == -1) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Receive a message from the server
    char buf[BUF_SIZE];
    if (recv(sock, buf, BUF_SIZE, 0) == -1) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    // Print the message from the server
    printf("%s\n", buf);

    // Close the socket
    close(sock);

    return EXIT_SUCCESS;
}