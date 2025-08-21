//Code Llama-13B DATASET v1.0 Category: Networking ; Style: energetic
/*
*  C Networking Example Program
*  Written in an energetic style
*
*  This program demonstrates the use of the `socket` and `bind` functions to create a TCP server.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CONNECTIONS 5
#define MAX_BUFFER 1024

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    // Setup the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CONNECTIONS) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock == -1) {
        perror("accept");
        exit(1);
    }

    // Receive data from the client
    char buffer[MAX_BUFFER];
    int bytes_received = recv(client_sock, buffer, MAX_BUFFER, 0);
    if (bytes_received == -1) {
        perror("recv");
        exit(1);
    }

    // Print the received data
    printf("Received: %s\n", buffer);

    // Send a response back to the client
    char response[] = "Hello, client!";
    if (send(client_sock, response, strlen(response), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Close the client socket
    close(client_sock);

    // Close the server socket
    close(sock);

    return 0;
}