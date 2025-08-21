//GEMINI-pro DATASET v1.0 Category: Networking ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CONNECTIONS 5

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CONNECTIONS) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept incoming connections
    int new_sock;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    while ((new_sock = accept(sock, (struct sockaddr *) &client_addr, &client_addr_len)) >= 0) {
        // Get the client's IP address and port
        char *client_ip = inet_ntoa(client_addr.sin_addr);
        int client_port = ntohs(client_addr.sin_port);

        // Print the client's information
        printf("Client connected: %s:%d\n", client_ip, client_port);

        // Handle the client's request
        char buffer[1024];
        int bytes_received;

        while ((bytes_received = recv(new_sock, buffer, sizeof(buffer), 0)) > 0) {
            // Process the request
            printf("Received %d bytes from client: %s\n", bytes_received, buffer);

            // Send a response back to the client
            char *response = "HTTP/1.1 200 OK\n\nHello world!";
            int bytes_sent = send(new_sock, response, strlen(response), 0);

            if (bytes_sent < 0) {
                perror("send");
                return EXIT_FAILURE;
            }
        }

        if (bytes_received == 0) {
            printf("Client disconnected: %s:%d\n", client_ip, client_port);
        } else {
            perror("recv");
            return EXIT_FAILURE;
        }

        // Close the client's socket
        close(new_sock);
    }

    // Close the server socket
    close(sock);

    return EXIT_SUCCESS;
}