//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: expert-level
// C Socket Programming Example
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int sock, port, n;
    struct sockaddr_in server, client;
    char message[256], buffer[256];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Initialize server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind socket to address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Accept incoming connection
    port = sizeof(struct sockaddr_in);
    client.sin_family = AF_INET;
    client.sin_addr.s_addr = INADDR_ANY;
    client.sin_port = htons(8080);

    n = accept(sock, (struct sockaddr *)&client, (socklen_t *)&port);
    if (n < 0) {
        perror("accept failed");
        exit(1);
    }

    // Receive incoming message
    while (1) {
        memset(buffer, 0, 256);
        n = recv(n, buffer, 256, 0);
        if (n <= 0) {
            break;
        }
        printf("%s", buffer);
    }

    // Send response
    strcpy(message, "Hello, client!");
    n = send(n, message, strlen(message), 0);
    if (n < 0) {
        perror("send failed");
        exit(1);
    }

    // Close socket
    close(sock);
    return 0;
}