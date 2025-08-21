//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd;

    // Initialize server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind socket to address and port
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 3);

    // Loop indefinitely to handle incoming connections
    while (1) {
        // Wait for incoming connection on socket
        client_fd = accept(sock, (struct sockaddr *)&client_addr, &client_len);

        // Handle incoming connection
        printf("New client connection from %s:%d\n",
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Read data from client
        char buffer[256];
        read(client_fd, buffer, 256);

        // Process client data
        printf("Client message: %s\n", buffer);

        // Send response back to client
        char *response = "Hello, client!";
        send(client_fd, response, strlen(response), 0);

        // Close client connection
        close(client_fd);
    }

    return 0;
}