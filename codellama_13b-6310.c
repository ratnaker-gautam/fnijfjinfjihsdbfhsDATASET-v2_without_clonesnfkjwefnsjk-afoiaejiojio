//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, client_sock, len;
    struct sockaddr_in server, client;
    char buffer[BUF_SIZE];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8000);

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server started and listening for incoming connections...\n");

    // Accept an incoming connection
    len = sizeof(client);
    client_sock = accept(sock, (struct sockaddr *)&client, &len);
    if (client_sock < 0) {
        perror("accept");
        exit(1);
    }

    printf("Client connected with IP address: %s\n", inet_ntoa(client.sin_addr));

    // Receive message from the client
    if (recv(client_sock, buffer, BUF_SIZE, 0) < 0) {
        perror("recv");
        exit(1);
    }

    // Print the received message
    printf("Client sent message: %s\n", buffer);

    // Send a message to the client
    if (send(client_sock, "Hello, client!", strlen("Hello, client!"), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Close the client socket
    close(client_sock);

    // Close the server socket
    close(sock);

    return 0;
}