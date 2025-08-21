//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

int main() {
    int sock1, sock2;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create socket 1 (client)
    sock1 = socket(AF_INET, SOCK_STREAM, 0);
    if (sock1 < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number for server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("192.168.1.100");
    server.sin_port = htons(PORT);

    // Connect to server
    if (connect(sock1, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        exit(1);
    }

    // Receive data from server
    read(sock1, buffer, 256);
    printf("Received message from server: %s\n", buffer);

    // Send data to server
    strcpy(buffer, "Hello, server!");
    send(sock1, buffer, strlen(buffer), 0);

    // Create socket 2 (server)
    sock2 = socket(AF_INET, SOCK_STREAM, 0);
    if (sock2 < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number for client
    client.sin_family = AF_INET;
    client.sin_addr.s_addr = inet_addr("192.168.1.101");
    client.sin_port = htons(PORT);

    // Bind socket 2 to address and port
    if (bind(sock2, (struct sockaddr *)&client, sizeof(client)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock2, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    // Accept incoming connection
    if ((sock1 = accept(sock2, (struct sockaddr *)&client, &client_len)) < 0) {
        perror("Accept failed");
        exit(1);
    }

    // Receive data from client
    read(sock1, buffer, 256);
    printf("Received message from client: %s\n", buffer);

    // Send data to client
    strcpy(buffer, "Hello, client!");
    send(sock1, buffer, strlen(buffer), 0);

    // Close sockets
    close(sock1);
    close(sock2);

    return 0;
}