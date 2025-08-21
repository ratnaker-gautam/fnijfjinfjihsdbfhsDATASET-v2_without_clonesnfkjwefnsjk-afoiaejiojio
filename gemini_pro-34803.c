//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

// Define the function to handle incoming connections
void handle_connection(int sockfd) {
    char buffer[MAX_BUFFER_SIZE] = {0};
    int read_size;

    // Receive data from the client
    while ((read_size = read(sockfd, buffer, MAX_BUFFER_SIZE)) > 0) {
        printf("Received: %s\n", buffer);

        // Echo back the data to the client
        write(sockfd, buffer, read_size);
    }

    if (read_size == 0) {
        printf("Client disconnected\n");
    } else {
        perror("recv failed");
    }
}

// Define the main function
int main() {
    int sockfd, new_sockfd;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(server_addr);

    // Create a socket for the server
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&server_addr, addrlen) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept incoming connections
        new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &addrlen);
        if (new_sockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Handle the incoming connection in a separate thread
        handle_connection(new_sockfd);
    }

    // Close the server socket
    close(sockfd);

    return 0;
}