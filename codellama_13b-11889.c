//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: irregular
/*
 * Unique C Client Server Application Example
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    char buffer[1024];
    int n;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Socket creation failed.");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("Binding failed.");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) == -1) {
        perror("Listen failed.");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for incoming connections...\n");

    // Accept incoming connections
    client_sock = accept(sock, (struct sockaddr *)&client, (socklen_t*)&n);
    if (client_sock == -1) {
        perror("Accept failed.");
        exit(EXIT_FAILURE);
    }

    printf("Client connected from %s:%d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Receive data from client
    n = recv(client_sock, buffer, 1024, 0);
    if (n == -1) {
        perror("Receive failed.");
        exit(EXIT_FAILURE);
    }

    printf("Received from client: %s\n", buffer);

    // Send data to client
    n = send(client_sock, "Hello client!", 12, 0);
    if (n == -1) {
        perror("Send failed.");
        exit(EXIT_FAILURE);
    }

    printf("Sent to client: Hello client!\n");

    // Close socket
    close(client_sock);
    close(sock);

    return 0;
}