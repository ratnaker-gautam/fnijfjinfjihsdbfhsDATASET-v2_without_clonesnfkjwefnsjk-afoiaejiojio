//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the maximum number of clients
#define MAX_CLIENTS 10

// Define the port number
#define PORT 8080

// Main function
int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(sockfd, MAX_CLIENTS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept connections
    int clientfd;
    while (1) {
        clientfd = accept(sockfd, NULL, NULL);
        if (clientfd == -1) {
            perror("accept");
            return EXIT_FAILURE;
        }

        // Handle the client
        char buffer[1024];
        while (1) {
            // Receive data from the client
            int bytes_received = recv(clientfd, buffer, sizeof(buffer), 0);
            if (bytes_received == -1) {
                perror("recv");
                return EXIT_FAILURE;
            }

            // Check if the client has closed the connection
            if (bytes_received == 0) {
                printf("Client closed the connection\n");
                break;
            }

            // Send data back to the client
            if (send(clientfd, buffer, bytes_received, 0) == -1) {
                perror("send");
                return EXIT_FAILURE;
            }
        }

        // Close the client connection
        close(clientfd);
    }

    // Close the server socket
    close(sockfd);

    return EXIT_SUCCESS;
}