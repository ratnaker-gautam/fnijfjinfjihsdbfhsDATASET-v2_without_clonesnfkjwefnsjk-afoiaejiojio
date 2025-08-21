//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 1024
#define MAX_MESSAGE_LENGTH 1024

struct client_info {
    int sock;
    char ip_address[INET_ADDRSTRLEN];
};

int main(void) {
    int listen_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_MESSAGE_LENGTH];
    struct client_info clients[MAX_CLIENT_CONNECTIONS];
    int i, j;

    // Create a socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to a specific address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);
    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    // Print the IP address and port of the client
    printf("Client connected from IP address: %s, port: %d\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Read and write data to the client
    while (1) {
        read(client_sock, buffer, MAX_MESSAGE_LENGTH);
        printf("Received message from client: %s\n", buffer);

        // Send a response back to the client
        strcpy(buffer, "Hello, client!");
        write(client_sock, buffer, strlen(buffer));
    }

    // Close the client socket
    close(client_sock);

    // Wait for incoming connections forever
    while (1) {
        // Do nothing, just wait for incoming connections
    }

    return 0;
}