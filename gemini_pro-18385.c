//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// A simple echo server using sockets
int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address and port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept connections and echo messages back to clients
    while (1) {
        // Accept a connection
        int client_sockfd = accept(sockfd, NULL, NULL);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }

        // Read the message from the client
        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));
        ssize_t bytes_read = recv(client_sockfd, buffer, sizeof(buffer), 0);
        if (bytes_read == -1) {
            perror("recv");
            close(client_sockfd);
            continue;
        } else if (bytes_read == 0) {
            printf("Client closed connection\n");
            close(client_sockfd);
            continue;
        }

        // Echo the message back to the client
        if (send(client_sockfd, buffer, bytes_read, 0) == -1) {
            perror("send");
            close(client_sockfd);
            continue;
        }

        // Close the client socket
        close(client_sockfd);
    }

    // Close the server socket
    close(sockfd);

    return EXIT_SUCCESS;
}