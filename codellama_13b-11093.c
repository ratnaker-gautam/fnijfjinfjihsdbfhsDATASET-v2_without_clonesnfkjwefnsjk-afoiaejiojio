//Code Llama-13B DATASET v1.0 Category: Networking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, n, len;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error: Could not create socket\n");
        return 1;
    }

    // Initialize the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error: Could not bind socket\n");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        printf("Error: Could not listen on socket\n");
        return 1;
    }

    printf("Listening for incoming connections...\n");

    // Accept incoming connections
    int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (client_sockfd < 0) {
        printf("Error: Could not accept incoming connection\n");
        return 1;
    }

    printf("Incoming connection accepted\n");

    // Receive data from the client
    memset(buffer, 0, 256);
    n = recv(client_sockfd, buffer, 256, 0);
    if (n < 0) {
        printf("Error: Could not receive data from client\n");
        return 1;
    }

    printf("Received data from client: %s\n", buffer);

    // Send data back to the client
    n = send(client_sockfd, "Hello, client!", 13, 0);
    if (n < 0) {
        printf("Error: Could not send data to client\n");
        return 1;
    }

    printf("Sent data to client: %s\n", "Hello, client!");

    // Close the client socket
    close(client_sockfd);

    // Close the server socket
    close(sockfd);

    return 0;
}