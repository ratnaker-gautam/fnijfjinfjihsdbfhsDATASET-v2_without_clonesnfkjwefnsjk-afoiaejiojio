//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAXLINE 1024

// Function to handle client connections
void handle_client(int sockfd) {
    char buffer[MAXLINE];
    int n;

    // Receive data from the client
    n = recv(sockfd, buffer, MAXLINE, 0);
    if (n < 0) {
        perror("Error receiving data from client");
        return;
    }

    // Process the data received from the client
    printf("Received data from client: %s\n", buffer);

    // Send data back to the client
    n = send(sockfd, "Hello from the server!", strlen("Hello from the server!") + 1, 0);
    if (n < 0) {
        perror("Error sending data to client");
        return;
    }

    // Close the client connection
    close(sockfd);
}

int main() {
    int server_sockfd, client_sockfd, portno;
    socklen_t client_len;
    struct sockaddr_in server_addr, client_addr;

    // Create a socket for the server
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Set the server address and port number
    memset((char *) &server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address and port number
    if (bind(server_sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket to address and port");
        return 1;
    }

    // Listen for client connections
    if (listen(server_sockfd, 5) < 0) {
        perror("Error listening for client connections");
        return 1;
    }

    // Accept client connections
    while (1) {
        client_len = sizeof(client_addr);
        client_sockfd = accept(server_sockfd, (struct sockaddr *) &client_addr, &client_len);
        if (client_sockfd < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Handle the client connection in a separate thread
        handle_client(client_sockfd);
    }

    // Close the server socket
    close(server_sockfd);

    return 0;
}