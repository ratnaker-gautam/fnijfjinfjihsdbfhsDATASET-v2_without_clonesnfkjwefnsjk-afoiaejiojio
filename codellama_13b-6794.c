//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: distributed
// Distributed Socket Programming Example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFSIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[BUFSIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket creation failed");
        exit(1);
    }

    // Bind socket to port
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    // Accept incoming connections
    client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    printf("Connection established with client %s:%d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Send data
    char *message = "Hello, client!";
    if (send(client_sock, message, strlen(message), 0) < 0) {
        perror("send failed");
        exit(1);
    }

    // Receive data
    if (recv(client_sock, buffer, BUFSIZE, 0) < 0) {
        perror("recv failed");
        exit(1);
    }

    printf("Received message: %s\n", buffer);

    // Close socket
    close(client_sock);
    close(sock);

    return 0;
}